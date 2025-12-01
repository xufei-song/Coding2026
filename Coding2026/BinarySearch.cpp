#include "common.h"
#include "Solution.h"

int Solution::binarysearch(vector<int>& arr, int k) {
    int i = 0, j = arr.size() - 1;

    while (i < j)
    {
        int mid = i + (j - i) / 2;
        if (arr[mid] == k) {
            i = mid;
            break;
        }
        else if (arr[mid] < k) {
            i = mid + 1;
        }
        else {
            j = mid - 1;
        }
    }

    while (arr[i] == k && i >= 0 && arr[i - 1] == k) {
        i--;
    }

    return (arr[i] == k) ? i : -1;
}