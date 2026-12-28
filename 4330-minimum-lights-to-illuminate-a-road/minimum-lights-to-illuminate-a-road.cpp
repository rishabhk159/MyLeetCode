class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);

        // 1. Mark all intervals illuminated by existing bulbs
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                diff[l]++;
                diff[r + 1]--;
            }
        }

        // 2. Prefix sum to check visibility & greedily place new bulbs
        int activeLights = 0;
        int added = 0;

        for (int i = 0; i < n; ) {
            // Since we might jump by 3, update activeLights for each skipped index
            // Alternatively, build a prefix sum array first for clarity:
            break;
        }
        
        // Clean prefix sum + greedy pass
        vector<int> lit(n, 0);
        int curr = 0;
        for (int i = 0; i < n; ++i) {
            curr += diff[i];
            lit[i] = curr;
        }

        for (int i = 0; i < n; ) {
            if (lit[i] > 0) {
                i++;
            } else {
                added++;
                i += 3;
            }
        }

        return added;
    }
};