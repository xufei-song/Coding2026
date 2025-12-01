#include "common.h"
#include "JobQueue.h"
#include "Solution.h"

int main1() {
	LOG("---------------start of this program------------");
	JobQueue* queue = new JobQueue();

	queue->Enqueue([]() {
		LOG("This is a test job 1");
		});

	// run in another thread
	std::thread worker([queue]() {
		queue->mockExcuting();
		});

	LOG("Worker thread started");
	
	LOG_DEBUG("sleep to make test thread run and wait our condition!");
	std::this_thread::sleep_for(std::chrono::milliseconds(5000));

	LOG_DEBUG("Mian wake up!");
	delete queue;
	LOG("JobQueue deleted in main thread");

	worker.join();
	LOG("---------------end of this program------------");

	return 0;
}

int main() {
	LOG("---------------start of this program------------");

	Solution solution;

	vector<int> input1 = {1,2,3};
	vector<int> input2 = { 4,5,1 };

	auto ret = solution.knapsack(4,input1, input2);

	LOG("Result: ", ret);

	LOG("---------------end of this program------------");
}