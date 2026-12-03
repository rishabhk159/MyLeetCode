class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // 1. Assign unique group IDs to items with group[i] == -1
        int totalGroups = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }

        // 2. Build Item Graph and Group Graph
        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupAdj(totalGroups);
        vector<int> groupIndegree(totalGroups, 0);

        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                // Item dependency
                itemAdj[prev].push_back(curr);
                itemIndegree[curr]++;

                // Group dependency (only if they belong to different groups)
                if (group[prev] != group[curr]) {
                    groupAdj[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }

        // 3. Topologically sort both graphs
        vector<int> sortedGroups = topologicalSort(groupAdj, groupIndegree, totalGroups);
        vector<int> sortedItems = topologicalSort(itemAdj, itemIndegree, n);

        // If either graph has a cycle, no valid ordering exists
        if (sortedGroups.empty() || sortedItems.empty()) {
            return {};
        }

        // 4. Bucket sorted items by their group (preserves intra-group topological order)
        vector<vector<int>> itemsByGroup(totalGroups);
        for (int item : sortedItems) {
            itemsByGroup[group[item]].push_back(item);
        }

        // 5. Assemble the final list following the sorted group order
        vector<int> result;
        result.reserve(n);
        for (int grp : sortedGroups) {
            for (int item : itemsByGroup[grp]) {
                result.push_back(item);
            }
        }

        return result;
    }

private:
    vector<int> topologicalSort(const vector<vector<int>>& adj, vector<int>& indegree, int count) {
        queue<int> q;
        for (int i = 0; i < count; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;
        order.reserve(count);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (int v : adj[u]) {
                if (--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        return order.size() == count ? order : vector<int>{};
    }
};
