#include "common.h"
#include "Solution.h"


//int Solution::knapsack(int W, vector<int>& val, vector<int>& wt) {
//	vector<int> dp(W + 1, 0);
//	vector<set<int>> dp_items(W + 1, set<int>());
//
//	for (int i = 1; i <= W; ++i) {
//		for (int j = 0; j < wt.size(); ++j) {
//			int selection = -1;
//			if (i - wt[j] >= 0 && dp_items[i - wt[j]].find(j) == dp_items[i - wt[j]].end() && dp[i] < dp[i - wt[j]] + val[j]) {
//				selection = j;
//			}
//			if (selection != -1) {
//				dp[i] = dp[i - wt[selection]] + val[selection];
//				dp_items[i].insert(selection);
//			}
//		}
//	}
//
//	int ret = dp[0];
//	for (int i = 1; i <= W; ++i) {
//		if (ret < dp[i]) {
//			ret = dp[i];
//		}
//	}
//	return ret;
//}


/**
 * @brief 0-1 背包问题：每个物品只能选或不选，求不超过容量 W 的最大总价值
 *
 * @param W    背包最大容量（非负整数）
 * @param val  每个物品的价值（val[i] >= 0）
 * @param wt   每个物品的重量（wt[i] > 0）
 * @return     能获得的最大总价值
 *
 * 时间复杂度：O(n * W)
 * 空间复杂度：O(W)
 */
int Solution::knapsack(int W, vector<int>& val, vector<int>& wt) {
    int n = val.size();

    // dp[w] 表示：在当前已考虑的物品中，使用容量不超过 w 时能获得的最大价值
    // 初始化为 0：表示“不选任何物品”时，所有容量下的价值都是 0（合法 base case）
    vector<int> dp(W + 1, 0);

    // 外层循环：逐个考虑每个物品（确保每个物品只被处理一次）
    for (int i = 0; i < n; ++i) {
        // 内层循环：从大到小遍历容量（关键！防止同一物品被重复选择）
        // 为什么倒序？
        //   - 因为我们希望 dp[w - wt[i]] 是“未包含当前物品 i”的状态（即前 i 个物品的结果）
        //   - 倒序保证：当计算 dp[w] 时，dp[w - wt[i]] 还没被本轮更新 → 仍是旧状态
        for (int w = W; w >= wt[i]; --w) {
            // 状态转移：
            //   1. 不选第 i 个物品：dp[w] 保持不变
            //   2. 选第 i 个物品：前提是 w >= wt[i]，
            //      此时价值 = dp[w - wt[i]]（前 i 个物品在剩余容量下的最优值） + val[i]
            // 取两者最大值
            dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
        }
    }

    // 最终答案：dp[W] 就是容量不超过 W 时的最大价值
    // （因为 dp 是单调不减的，dp[W] 一定是最大值，但为了严谨也可用 max_element）
    return dp[W];
}