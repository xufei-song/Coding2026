#include "common.h"
using namespace std;

class Solution {
public:
    int countPalindromicSubsequence(string s);

    // ⭐⭐⭐
    // 912. 排序数组 https://leetcode.cn/problems/sort-an-array/description/?envType=problem-list-v2&envId=sorting
    // 这是一套基础的排序问题
    // 分类：快速排序
    vector<int> sortArray(vector<int>& nums);

    // ⭐⭐⭐
    // https://www.geeksforgeeks.org/problems/m-coloring-problem-1587115620/1
	// M 着色问题问题
    // 分裂：回溯
    bool graphColoring(int v, vector<vector<int>>& edges, int m);

	// ⭐
    // https://www.geeksforgeeks.org/problems/wave-array-1587115621/1
	// 波浪数组
    void sortInWave(vector<int>& arr);

	// ⭐
    // https://www.geeksforgeeks.org/problems/k-largest-elements4206/1
	// 数组中最大的 K 个元素
    vector<int> kLargest(vector<int>& arr, int k);

    // ⭐⭐
    // https://www.geeksforgeeks.org/problems/binary-search-1587115620/1
    // 分类：Binary Search
    int binarysearch(vector<int>& arr, int k);

	// ⭐⭐⭐
    // https://www.geeksforgeeks.org/problems/merge-sort/1
	// 分类：归并排序
    void mergeSort(vector<int>& arr, int l, int r);

    // 【错】⭐⭐
    // 背包问题
    // https://www.geeksforgeeks.org/problems/0-1-knapsack-problem0945/1
	// 分类：动态规划
    int knapsack(int W, vector<int>& val, vector<int>& wt);
};