#include "common.h"
#include "Solution.h"

unordered_map<int, vector<int>> records;

bool checkExist(unordered_map<int, vector<int>> &records, 
	int start, int end, int pos) {
	
	if (records.find(pos) == records.end())
		return false;

	for (auto p: records[pos]) {
		if (p > start && p < end)
			return true;
	}

	return false;
}

int checkAllAlpha(unordered_map<int, vector<int>>& records,
	int start, int end) {
	int count = 0;
	for (int i = 0; i < 26; ++i) {
		if (checkExist(records, start, end, i))
			count++;
	}
	return count;
}

int Solution::countPalindromicSubsequence(string s) {
	int ret = 0;
	unordered_set<char> hashSet;
	for (auto i = 0; i < s.size(); ++i) {
		int pos = s[i] - 'a';

		records[pos].push_back(i);
	}

	for (auto i = 0; i < s.size(); ++i) {
		if (hashSet.find(s[i]) != hashSet.end()) continue;

		for (auto j = s.size() - 1; j > i + 1; --j) {
			
			if (s[i] == s[j]) {
				if (hashSet.find(s[i]) == hashSet.end()) {
					ret += checkAllAlpha(records, i, j);
					LOG(s[i], " ", ret);
					hashSet.insert(s[i]);
				}
			}
		}
	}

	return ret;
}