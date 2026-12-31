/*
 * File:    F.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces Round 1143 (Div. 3) - Problem F
 *
 *   Person i can guide a group of exactly a[i] people, including themselves. Find the maximum
 *   number of non-overlapping groups of consecutive people, each with at least one guide.
 *   Some people may remain ungrouped.
 *
 * Idea (greedy, earliest finish):
 *   Scan the people after the last group. A segment of length len contains a valid group iff
 *   its minimum value k is at most len. We can then choose k consecutive people that include
 *   the person with value k. Take the first group we can finish and restart the scan.
 *   Finishing this early leaves as much room as possible for the remaining groups.
 *
 * Complexity: O(n) time, O(n) space per test case.
 */

#include <iostream>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    int minval = a[0];
    int len = 0;
    int ans = 0;

    for (int i = 0; i < n; i++) {
        if (a[i] < minval) {
            minval = a[i];
        }
        len++;

        if (minval <= len) {
            ans++;
            len = 0;   // the next group can start at i + 1
            minval = 1e9 + 10;
        }
    }
    std::cout << ans << '\n';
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
