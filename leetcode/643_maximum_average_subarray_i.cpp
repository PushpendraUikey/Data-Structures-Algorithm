/*
 * File:    643-maxAvgSubarr.cpp
 * Author:  Pushpendra Uikey
 * Problem: LeetCode 643 - Maximum Average Subarray I
 *
 *   Given an integer array nums and an integer k, return the maximum average of a
 *   contiguous subarray of length exactly k.
 *
 * Idea (fixed-size sliding window):
 *   All windows have the same length k, so the maximum average belongs to the maximum sum.
 *   Slide the window one step at a time: add the element entering on the right and subtract
 *   the one leaving on the left, so each step is O(1). Divide by k only once at the end.
 *
 * Complexity: O(n) time, O(1) extra space.
 */

#include <algorithm>
#include <vector>

class Solution {
public:
    double findMaxAverage(std::vector<int>& nums, int k) {
        long long sum = 0;                    // integer sums: exact, no rounding drift
        for (int i = 0; i < k; i++) sum += nums[i];
        long long maxSum = sum;

        for (int i = k; i < (int)nums.size(); i++) {
            sum += nums[i] - nums[i - k];     // nums[i] enters, nums[i - k] leaves
            maxSum = std::max(maxSum, sum);
        }
        return (double)maxSum / k;
    }
};
