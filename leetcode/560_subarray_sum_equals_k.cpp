/*
 * File:    560-subarrSumEqualK.cpp
 * Author:  Pushpendra Uikey
 * Problem: LeetCode 560 - Subarray Sum Equals K
 *
 *   Given an integer array nums (values may be negative) and an integer k, count the
 *   contiguous non-empty subarrays whose sum equals k.
 *
 * Idea (prefix sums + hash of seen prefixes):
 *   Let P[i] = nums[0] + ... + nums[i-1], with P[0] = 0. Subarray nums[l..r] has sum
 *   P[r+1] - P[l], so it equals k iff P[l] = P[r+1] - k.
 *   Scan left to right keeping a count of every prefix sum seen so far. At each r, the number
 *   of subarrays ending at r with sum k is the count of (currSum - k).
 *   P[0] = 0 is stored before the scan, so subarrays starting at index 0 are counted.
 *
 *   Sliding window doesn't work here: with negative numbers, the sum doesn't grow as the
 *   window grows.
 *
 * Complexity:
 *   Efficient:   O(n log n) time (std::map), O(n) space.
 *   Inefficient: O(n^2) time, O(1) space (every start, extend to every end).
 * int is safe: |sum| <= 2*10^4 * 1000 = 2*10^7, and |k| <= 10^7.
 */

#include <map>
#include <vector>

class Efficient {
public:
    int subarraySum(std::vector<int>& nums, int k) {
        std::map<int, int> prefixCount;   // prefix sum -> how many times it has appeared
        prefixCount[0] = 1;               // the empty prefix P[0]

        int currSum = 0;
        int count = 0;
        for (int x : nums) {
            currSum += x;
            // Each earlier prefix equal to currSum - k starts a subarray ending here with sum k.
            auto it = prefixCount.find(currSum - k);
            if (it != prefixCount.end()) {
                count += it->second;
            }
            prefixCount[currSum]++;       // add AFTER the lookup, so the subarray is non-empty
        }
        return count;
    }
};

class Inefficient {
public:
    int subarraySum(std::vector<int>& nums, int k) {
        int n = nums.size();
        int count = 0;
        for (int i = 0; i < n; i++) {
            int sum = 0;                  // sum of nums[i..j]
            for (int j = i; j < n; j++) {
                sum += nums[j];
                if (sum == k) count++;
            }
        }
        return count;
    }
};
