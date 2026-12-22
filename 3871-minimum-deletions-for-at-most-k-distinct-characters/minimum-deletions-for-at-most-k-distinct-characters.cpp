
class Solution {
public:
    int minDeletion(string s, int k) {
        unordered_map<char, int> freq;

        for (char c : s) {
            freq[c]++;
        }

        vector<int> v;

        for (auto it : freq) {
            v.push_back(it.second);
        }

        sort(v.begin(), v.end());

        int ans = 0;
        int remove = v.size() - k;

        for (int i = 0; i < remove; i++) {
            ans += v[i];
        }

        return ans;
    }
};
