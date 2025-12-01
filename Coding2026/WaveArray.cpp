#include "common.h"
#include "Solution.h"	


void Solution::sortInWave(vector<int>& arr) {
    for (auto i = 0; i < arr.size(); i = i + 2) {
        int next = i + 1;
        if (next < arr.size()) {
            if (arr[i] < arr[next]) {
                swap(arr[i], arr[next]);
            }
        }
    }
}