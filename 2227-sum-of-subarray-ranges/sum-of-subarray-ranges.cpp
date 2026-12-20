
class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        long long maxi = 0, mini = 0;

        // Calculate sum of subarray maximums
        stack<int> st;

        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                   (i == n || nums[st.top()] < nums[i])) {

                int mid = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();
                int right = i;

                maxi += 1LL * nums[mid] *
                        (mid - left) * (right - mid);
            }

            st.push(i);
        }

        // Calculate sum of subarray minimums
        while (!st.empty()) st.pop();

        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                   (i == n || nums[st.top()] > nums[i])) {

                int mid = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();
                int right = i;

                mini += 1LL * nums[mid] *
                        (mid - left) * (right - mid);
            }

            st.push(i);
        }

        return maxi - mini;
    }
};
