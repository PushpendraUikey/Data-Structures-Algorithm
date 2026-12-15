/*
 * File:    1398C.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces 1398C - Good Subarrays
 *
 *   Given an array of n digits (as a string), count the subarrays whose sum equals their length.
 *
 * Idea:
 *   Let P[i] = sum of the first i digits. Subarray (l, r] is good iff
 *     P[r] - P[l] = r - l   <=>   P[r] - r = P[l] - l
 *   So every pair of indices in 0..n with the same value of P[i] - i gives one good subarray.
 *   A value that appears cnt times gives cnt * (cnt - 1) / 2 pairs.
 *
 * Complexity: O(n log n) per test case (std::map).
 */

#include <iostream>
#include <map>
#include <string>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::string s;
    std::cin >> s;

    std::vector<int> prefix(n + 1, 0);
    std::map<int, long long> diffCount;   // value of prefix[i] - i -> how many i have it
    diffCount[0] = 1;                     // i = 0 (empty prefix): subarrays starting at the first digit
    for (int i = 1; i <= n; i++) {
        prefix[i] = prefix[i - 1] + (s[i - 1] - '0');
        diffCount[prefix[i] - i]++;
    }

    long long goodSubarrays = 0;
    for (const auto& [diff, cnt] : diffCount) {
        goodSubarrays += cnt * (cnt - 1) / 2;   // pairs l < r with the same diff
    }
    std::cout << goodSubarrays << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int tt;
    std::cin >> tt;
    while (tt--) {
        solve();
    }
}
