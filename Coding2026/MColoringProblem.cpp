#include "common.h"
#include "Solution.h"	

using namespace std;
#define DEBUG_COLOR 0

bool search(int v, const vector<vector<int>>& graph, int m, vector<int>& colors, int node) {
	bool isFound = true;
	for (auto it : colors) {
		if (it == DEBUG_COLOR)
			isFound = false;
	}

	if (isFound) {
		return true;
	}

	for (auto i = 0; i < colors.size(); ++i) {
		if (colors[i] == DEBUG_COLOR) {

			for (auto color = 1; color <= m; ++color) { // 检查是否可以着色
				bool canColor = true;
				for (auto j = 0; j < graph[i].size(); ++j) {
					if (graph[i][j] == 1 && colors[j] == color) {
						canColor = false;
						break;
					}
				}
				if (canColor) {
					colors[i] = color;
					if (search(v, graph, m, colors, i)) {
						return true;
					}
					colors[i] = DEBUG_COLOR; // 回溯
				}
			}

			return false; // 如果没有颜色可以着色，返回 false
		}
	}
	
	return false;
}

bool Solution::graphColoring(int v, vector<vector<int>>& edges, int m) {
	vector<vector<int>> graph(v, vector<int>(v,0));
	for (const auto& edge : edges) {
		int u = edge[0];
		int w = edge[1];
		graph[u][w] = 1;
		graph[w][u] = 1;
	}

	vector<int> colors(v, 0);

	return search(v, graph, m, colors, 0);
}