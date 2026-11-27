#include <algorithm>
#include <cstddef>
#include <vector>

using std::vector;

class Solution {
public:
    vector<vector<int>> criticalConnections(
        int n, vector<vector<int>>& connections) {
        vector<vector<int>> graph(n);
        for (const auto& edge : connections) {
            graph[edge[0]].push_back(edge[1]);
            graph[edge[1]].push_back(edge[0]);
        }

        vector<int> discovered(n, -1);
        vector<int> low(n);
        vector<int> parent(n, -1);
        vector<std::size_t> nextNeighbor(n, 0);
        vector<int> stack;
        stack.reserve(n);
        vector<vector<int>> bridges;
        int timer = 0;

        for (int start = 0; start < n; ++start) {
            if (discovered[start] != -1) {
                continue;
            }
            discovered[start] = low[start] = timer++;
            stack.push_back(start);

            while (!stack.empty()) {
                int vertex = stack.back();

                if (nextNeighbor[vertex] < graph[vertex].size()) {
                    int neighbor = graph[vertex][nextNeighbor[vertex]++];
                    if (neighbor == parent[vertex]) {
                        continue;
                    }
                    if (discovered[neighbor] == -1) {
                        parent[neighbor] = vertex;
                        discovered[neighbor] = low[neighbor] = timer++;
                        stack.push_back(neighbor);
                    } else {
                        low[vertex] = std::min(low[vertex], discovered[neighbor]);
                    }
                } else {
                    stack.pop_back();
                    int previous = parent[vertex];
                    if (previous != -1) {
                        if (low[vertex] > discovered[previous]) {
                            bridges.push_back({previous, vertex});
                        }
                        low[previous] = std::min(low[previous], low[vertex]);
                    }
                }
            }
        }
        return bridges;
    }
};
