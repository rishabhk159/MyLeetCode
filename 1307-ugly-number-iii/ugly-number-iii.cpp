#include <numeric>

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long A = a, B = b, C = c;
        
        // Precompute pairwise and triple LCMs using 64-bit integers to avoid overflow
        long long ab = std::lcm(A, B);
        long long bc = std::lcm(B, C);
        long long ac = std::lcm(A, C);
        long long abc = std::lcm(ab, C);

        long long low = 1, high = 2000000000LL;
        
        while (low < high) {
            long long mid = low + (high - low) / 2;
            long long count = (mid / A) + (mid / B) + (mid / C)
                            - (mid / ab) - (mid / bc) - (mid / ac)
                            + (mid / abc);
            
            if (count < n) {
                low = mid + 1;
            } else {
                high = mid;
            }
        }
        
        return static_cast<int>(low);
    }
};