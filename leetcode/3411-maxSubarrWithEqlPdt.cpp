#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxLength(vector<int>& nums) {
        int maxlen = 1;
        int maxpdt = 50400;  // from constraint (5040 x 10 : lcm X gcd)
        int n = nums.size();
        for(int i=0; i<n; i++) {
            int pdt = nums[i];
            int lcmt = nums[i];
            int gcdt = nums[i];
            for(int j=i-1; j>=0; j--) {
                pdt *= nums[j];
                if(pdt > maxpdt) {
                    break;
                }
                lcmt = lcm(lcmt, nums[j]);
                gcdt = gcd(gcdt, nums[j]);
                if(pdt == lcmt*gcdt) {
                    maxlen = max(maxlen, i-j+1);
                }
            }
        }

        return maxlen;
    }
};
