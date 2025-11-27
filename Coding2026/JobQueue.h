#pragma once

#include <queue>
#include <mutex>
#include <functional>
#include "common.h"
#include <condition_variable>
#include <thread>

class JobQueue {

public:
	~JobQueue() {
		LOG_DEBUG("~JobQueue in");
		std::lock_guard<std::mutex> lock(queueMutex);
		isShutDown = true;
		LOG_DEBUG("~JobQueue notify all threads");
		condition.notify_all();
		LOG_DEBUG("~JobQueue out");
	}

	void mockExcuting() {
		LOG_DEBUG("mockExcuting in");
		try {
			while (true) {
				LOG_DEBUG("mockExcuting try to aquire mutex");
				std::unique_lock<std::mutex> lock(queueMutex);
				LOG_DEBUG("mockExcuting try to wait conditions");

				condition.wait(lock, [this]() {
					return  isShutDown;
					});
				LOG_DEBUG("mockExcuting can executed");
			}
		} catch (const std::exception& e) {
			LOG_ERROR("mockExcuting exception: ", e.what());
		
		}

		LOG_DEBUG("mockExcuting out");
	}


	// Add a job to the queue
	template <typename Func>
	void Enqueue(Func&& job)
	{
		std::lock_guard<std::mutex> lock(queueMutex);
		jobs.push(std::forward<Func>(job));
		LOG("Job enqueued. Queue size: ", jobs.size());
	}

	// Execute the next job in the queue
	bool ExecuteNext()
	{
		std::lock_guard<std::mutex> lock(queueMutex);
		
		if (jobs.empty())
		{
			LOG_WARNING("Job queue is empty");
			return false;
		}

		auto job = jobs.front();
		jobs.pop();
		lock.~lock_guard();  // Unlock before executing to allow other threads to enqueue

		try
		{
			job();
			LOG("Job executed successfully");
		}
		catch (const std::exception& e)
		{
			LOG_ERROR("Job execution failed: ", e.what());
			return false;
		}

		return true;
	}

	// Get the current size of the queue
	size_t GetSize() const
	{
		std::lock_guard<std::mutex> lock(queueMutex);
		return jobs.size();
	}

	// Check if queue is empty
	bool IsEmpty() const
	{
		std::lock_guard<std::mutex> lock(queueMutex);
		return jobs.empty();
	}

	// Clear all jobs from the queue
	void Clear()
	{
		std::lock_guard<std::mutex> lock(queueMutex);
		while (!jobs.empty())
		{
			jobs.pop();
		}
		LOG("Job queue cleared");
	}

private:
	std::queue<std::function<void()>> jobs;
	mutable std::mutex queueMutex;
	bool isShutDown = false;
	std::condition_variable condition;
};