/*
 * File:    724-findPivotIdx.cpp
 * Author:  Pushpendra Uikey
 * Problem: LeetCode 724 - Find Pivot Index
 *
 *   Return the leftmost index i where the sum of the elements strictly to its left equals the
 *   sum of the elements strictly to its right (an empty side sums to 0). Return -1 if none.
 *
 * Idea (running left and right sums):
 *   Start with rightSum = total and leftSum = 0. At each i, remove nums[i] from rightSum, so
 *   both sums now exclude nums[i], and compare. Then move nums[i] into leftSum.
 *   Scanning left to right, the first match is the leftmost pivot.
 *
 * Complexity: O(n) time, O(1) extra space.
 * int is safe: |sum| <= 10^4 * 1000 = 10^7.
 */

#include <numeric>
#include <vector>

class Solution {
public:
    int pivotIndex(std::vector<int>& nums) {
        int rightSum = std::accumulate(nums.begin(), nums.end(), 0);
        int leftSum = 0;

        for (int i = 0; i < (int)nums.size(); i++) {
            rightSum -= nums[i];          // now the sum of nums[i+1..n-1]
            if (leftSum == rightSum) {
                return i;
            }
            leftSum += nums[i];           // now the sum of nums[0..i]
        }
        return -1;
    }
};
