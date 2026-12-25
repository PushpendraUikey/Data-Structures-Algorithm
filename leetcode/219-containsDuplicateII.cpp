/*
 * File:    219-containsDuplicateII.cpp
 * Author:  Pushpendra Uikey
 * Problem: LeetCode 219 - Contains Duplicate II
 *
 *   Given an integer array nums and an integer k, return true if there are two distinct indices
 *   i and j with nums[i] == nums[j] and |i - j| <= k.
 *
 * Idea (sliding window of size k + 1):
 *   Two equal values at distance <= k always fit together in some window of k + 1 consecutive
 *   elements. Keep a count of each value inside the window; if a value's count reaches 2,
 *   there is a nearby duplicate.
 *
 * Complexity: O(n) time on average (hash map), O(n) space: values whose count drops to 0 are
 *             never erased, so the map keeps every distinct value seen so far.
 */

#include <algorithm>
#include <unordered_map>
#include <vector>

class Solution {
public:
    bool containsNearbyDuplicate(std::vector<int>& nums, int k) {
        std::unordered_map<int, int> count;   // value -> occurrences inside the current window
        int n = nums.size();
        int window = k + 1;                   // indices i..i+k: all pairs at distance <= k

        // Fill the first window.
        for (int i = 0; i < std::min(window, n); i++) {
            if (++count[nums[i]] > 1) return true;
        }

        // Slide: nums[i] enters, nums[i - window] leaves.
        for (int i = window; i < n; i++) {
            count[nums[i]]++;
            count[nums[i - window]]--;
            if (count[nums[i]] > 1) return true;
        }
        return false;
    }
};
