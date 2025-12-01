#include "common.h"
#include "Solution.h"


vector<int> Solution::kLargest(vector<int>& arr, int k) {
	priority_queue<int, vector<int>, less<int>> maxHeap;

	for (auto& it : arr) {
		maxHeap.emplace(it);
	}

	int i = 0; 
	vector<int> result(0);
	while (i < k && !maxHeap.empty()) {
		result.push_back( maxHeap.top() );
		maxHeap.pop();
		++i;
	}

	return result;
}