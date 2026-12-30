class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
        unordered_map<string, int> freq;
        
        // First pass: count the frequency of each string
        for (const string& s : arr) {
            freq[s]++;
        }
        
        // Second pass: find the kth string with frequency 1 in original order
        for (const string& s : arr) {
            if (freq[s] == 1) {
                k--;
                if (k == 0) {
                    return s;
                }
            }
        }
        
        return "";
    }
};