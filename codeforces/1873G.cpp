/*
 * File:    1873G.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces 1873G - ABBC or BACB
 *
 *   s consists of 'A' and 'B'. Operations: "AB" -> "BC" or "BA" -> "CB", each gives a coin.
 *   Find the maximum number of coins.
 *
 * Idea:
 *   Each operation turns one A into C. A B can eat all A's on ONE side of it (it can't turn back).
 *   The B's split s into (#B + 1) runs of A's, and each B clears one adjacent run.
 *   - Some run is empty (s starts/ends with B, or has "BB")  ->  answer = #A
 *   - Otherwise the shortest run is left over                ->  answer = #A - shortest run
 *
 * Complexity: O(|s|) per test case.
 */

#include <algorithm>
#include <iostream>
#include <string>

void solve() {
    std::string s;
    std::cin >> s;

    int n = s.length();
    int curRun = 0;            // length of the current run of A's
    int minRun = n;            // shortest run of A's
    int countB = 0;
    bool hasEmptyRun = false;

    // A trailing B leaves an empty run the loop can't see (a leading B is caught in the loop).
    if (s[n - 1] == 'B') {
        hasEmptyRun = true;
    }
    for (int i = 0; i < n; i++) {
        if (s[i] == 'A') {
            curRun++;
        } else {
            countB++;
            if (curRun > 0) {
                minRun = std::min(minRun, curRun);
                curRun = 0;
            } else {
                hasEmptyRun = true;   // leading B or "BB"
            }
        }
    }
    if (curRun > 0) {
        minRun = std::min(minRun, curRun);
    }

    int countA = n - countB;
    int ans = hasEmptyRun ? countA : countA - minRun;   // no B at all: n - n = 0
    std::cout << ans << "\n";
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
