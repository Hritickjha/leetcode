// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

class Solution {
public:
    int firstBadVersion(int n) {
        int low = 1, high = n;
        
        while (low < high) {
            int mid = low + (high - low) / 2;   // avoids integer overflow
            
            if (isBadVersion(mid))
                high = mid;       // mid may be the first bad one, so keep it
            else
                low = mid + 1;    // first bad one is after mid
        }
        
        return low;               // low == high
    }
};