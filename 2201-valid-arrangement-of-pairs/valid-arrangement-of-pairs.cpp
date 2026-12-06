#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> netDegree; // outDegree - inDegree

        for (const auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            netDegree[u]++;
            netDegree[v]--;
        }

        // Default to any valid starting node (for Eulerian circuit)
        int startNode = pairs[0][0];
        
        // Check if there is a specific start node for an Eulerian path
        for (const auto& [node, deg] : netDegree) {
            if (deg == 1) {
                startNode = node;
                break;
            }
        }

        // Iterative Hierholzer's Algorithm to avoid recursion stack overflow
        vector<int> path;
        vector<int> st = {startNode};

        while (!st.empty()) {
            int u = st.back();
            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                st.push_back(v);
            } else {
                path.push_back(u);
                st.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> result;
        result.reserve(pairs.size());
        for (int i = 0; i < (int)path.size() - 1; ++i) {
            result.push_back({path[i], path[i + 1]});
        }

        return result;
    }
};