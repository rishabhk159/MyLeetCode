class Solution {
private:
    vector<int> parent;
    
    int find(int i) {
        if (parent[i] == i) {
            return i;
        }
        return parent[i] = find(parent[i]);
    }
    
    void unite(int i, int j) {
        int rootI = find(i);
        int rootJ = find(j);
        if (rootI != rootJ) {
            parent[rootI] = rootJ;
        }
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        
        vector<bool> result;
        result.reserve(requests.size());
        
        for (const auto& req : requests) {
            int rootU = find(req[0]);
            int rootV = find(req[1]);
            
            if (rootU == rootV) {
                result.push_back(true);
                continue;
            }
            
            bool canBeFriends = true;
            for (const auto& res : restrictions) {
                int rootX = find(res[0]);
                int rootY = find(res[1]);
                
                if ((rootX == rootU && rootY == rootV) || (rootX == rootV && rootY == rootU)) {
                    canBeFriends = false;
                    break;
                }
            }
            
            if (canBeFriends) {
                unite(rootU, rootV);
            }
            result.push_back(canBeFriends);
        }
        
        return result;
    }
};