/*
 * File:    525-ContiguousArray.cpp
 * Author:  Pushpendra Uikey
 * Problem: LeetCode 525 - Contiguous Array
 *
 *   Given a binary array nums, return the length of the longest contiguous subarray with an
 *   equal number of 0s and 1s.
 *
 * Idea (prefix sums + first occurrence):
 *   Count a 1 as +1 and a 0 as -1. A subarray has equal 0s and 1s iff its sum is 0, i.e. the
 *   prefix sums at its two ends are equal. For each prefix sum, remember the FIRST index where
 *   it appeared; the longest subarray ending at i starts right after that index.
 *   firstSeen[0] = -1 (the empty prefix) handles subarrays that start at index 0.
 *
 * Complexity: O(n) time on average (hash map), O(n) space.
 */

#include <algorithm>
#include <unordered_map>
#include <vector>

class Solution {
public:
    int findMaxLength(std::vector<int>& nums) {
        std::unordered_map<int, int> firstSeen;   // prefix sum -> first index where it appeared
        firstSeen[0] = -1;

        int currSum = 0;
        int maxLen = 0;
        for (int i = 0; i < (int)nums.size(); i++) {
            currSum += (nums[i] == 1) ? 1 : -1;   // 0 counts as -1; nums is left unchanged
            auto it = firstSeen.find(currSum);
            if (it != firstSeen.end()) {
                maxLen = std::max(maxLen, i - it->second);
            } else {
                firstSeen[currSum] = i;           // store only the first time: keeps subarrays longest
            }
        }
        return maxLen;
    }
};
