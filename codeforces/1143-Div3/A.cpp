/*
 * File:    A.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces Round 1143 (Div. 3) - Problem A
 *
 *   An alarm is first scheduled for minute a. A ring scheduled inside the quiet hour [l, r] is
 *   postponed to minute r + 1. Each actual ring schedules the next one d minutes later.
 *   Find the minute of the k-th ring.
 *
 * Idea (simulation):
 *   k <= 100, so simulate every ring: move d minutes ahead, then postpone if it lands in [l, r].
 *   The next ring is counted from the ACTUAL ring time, so the postponed value is kept in a.
 *
 * Complexity: O(k) per test case.
 */

#include <iostream>

void solve() {
    int a, d, l, r, k;
    std::cin >> a >> d >> l >> r >> k;

    // First ring.
    if (a >= l && a <= r) {
        a = r + 1;
    }
    // The remaining k - 1 rings.
    for (int ring = 2; ring <= k; ring++) {
        a += d;
        if (a >= l && a <= r) {
            a = r + 1;
        }
    }
    std::cout << a << '\n';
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
