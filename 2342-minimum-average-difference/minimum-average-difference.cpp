class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long totalSum = 0;
        for (int num : nums) {
            totalSum += num;
        }

        long long prefixSum = 0;
        long long minDiff = LLONG_MAX;
        int bestIndex = 0;

        for (int i = 0; i < n; ++i) {
            prefixSum += nums[i];
            long long leftAvg = prefixSum / (i + 1);

            long long rightCount = n - i - 1;
            long long rightAvg = (rightCount == 0) 
                                 ? 0 
                                 : (totalSum - prefixSum) / rightCount;

            long long diff = abs(leftAvg - rightAvg);
            if (diff < minDiff) {
                minDiff = diff;
                bestIndex = i;
            }

            // Absolute difference cannot go below 0
            if (minDiff == 0) return bestIndex;
        }

        return bestIndex;
    }
};