#include "common.h"
#include "Solution.h"


int findMiddleValue(vector<int>& nums, int begin, int end) {
	int mid = begin + (end - begin) / 2;
	if ((nums[begin] <= nums[mid] && nums[mid] <= nums[end]) ||
		(nums[end] <= nums[mid] && nums[mid] <= nums[begin]))
		return mid;
	else if ((nums[mid] <= nums[begin] && nums[begin] <= nums[end]) ||
		(nums[end] <= nums[begin] && nums[begin] <= nums[mid]))
		return begin;
	else
		return end;
}

void quickSort(vector<int>& nums, int begin, int end) {
	if (begin >= end)
		return;

	// optimize to find the middle value as pivot
	int mid = findMiddleValue(nums, begin, end);
	
	if (mid != begin) {
		int temp = nums[begin]; nums[begin] = nums[mid]; nums[mid] = temp;
	}
	

	int x = nums[begin], i = begin, j = end;

	while (i < j) {
		while (j > i && nums[j] >= x) --j;

		if (j > i) {
			int temp = nums[j]; nums[j] = nums[i]; nums[i] = temp;
		}

		while (i < j && nums[i] < x) ++i;

		if (i < j) {
			int temp = nums[j]; nums[j] = nums[i]; nums[i] = temp;
		}
	}

	quickSort(nums, begin, i - 1);
	quickSort(nums, i + 1, end);
}

vector<int> Solution::sortArray(vector<int>& nums) {
	quickSort(nums, 0, nums.size() -1);

	return nums;
}