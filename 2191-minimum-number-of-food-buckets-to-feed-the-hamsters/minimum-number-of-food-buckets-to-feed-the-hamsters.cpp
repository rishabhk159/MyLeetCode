#include <string>

using namespace std;

class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int buckets = 0;

        for (int i = 0; i < n; ++i) {
            if (hamsters[i] == 'H') {
                // Already fed by a bucket placed to its left
                if (i > 0 && hamsters[i - 1] == 'B') {
                    continue;
                }
                
                // Greedily prefer placing a bucket to the right (can also feed i + 2)
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    hamsters[i + 1] = 'B';
                    buckets++;
                } 
                // Otherwise, place a bucket to the left if empty
                else if (i > 0 && hamsters[i - 1] == '.') {
                    hamsters[i - 1] = 'B';
                    buckets++;
                } 
                // Surrounded by hamsters or boundaries
                else {
                    return -1;
                }
            }
        }

        return buckets;
    }
};