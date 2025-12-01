#include "common.h"
#include "Solution.h"

void Solution::mergeSort(vector<int>& arr, int l, int r) {
	if (l >= r)
		return;

	int mid = l + (r - l) / 2;

	mergeSort(arr, l, mid);
	mergeSort(arr, mid + 1, r);

	// merge two sorted halves
	vector<int> temp(0);

	int sl = l, sr = mid + 1;
	while (sl <= mid && sr <= r) {
		temp.push_back(arr[sl] < arr[sr] ? arr[sl++] : arr[sr++]);
	}

	while( sl <= mid) {
		temp.push_back(arr[sl++]);
	}

	while (sr <= r) {
		temp.push_back(arr[sr++]);
	}

	for (int i = 0; i < temp.size(); i++) {
		arr[l + i] = temp[i];
	}
}