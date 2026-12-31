/*
 * File:    303-rangeSumQuery-Immutable.cpp
 * Author:  Pushpendra Uikey
 * Problem: LeetCode 303 - Range Sum Query - Immutable
 *
 *   Given an array nums that never changes, answer many queries sumRange(left, right):
 *   the sum of nums[left..right] (inclusive).
 *
 * Idea (prefix sums):
 *   presum[i] = nums[0] + ... + nums[i-1], with presum[0] = 0 (the sum of nothing).
 *   Then sum(left..right) = presum[right + 1] - presum[left]: everything up to right,
 *   minus everything before left. The extra 0 at the front means left = 0 needs no special case.
 *
 * Complexity: O(n) to build, O(1) per query, O(n) extra space.
 * int is safe: |sum| <= 10^4 * 10^5 = 10^9 < 2^31.
 */

#include <vector>

class NumArray {
    std::vector<int> presum;   // presum[i] = sum of the first i elements, size n + 1

public:
    NumArray(std::vector<int>& nums) {
        int n = nums.size();
        presum.assign(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            presum[i] = presum[i - 1] + nums[i - 1];
        }
    }

    int sumRange(int left, int right) {
        return presum[right + 1] - presum[left];
    }
};
