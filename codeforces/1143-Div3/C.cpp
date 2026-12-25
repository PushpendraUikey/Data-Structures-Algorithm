/*
 * File:    C.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces Round 1143 (Div. 3) - Problem C
 *
 *   n people stand in a row, and each may clap once at any time >= 0. A clap by j at time s is
 *   heard by i at time s + |i - j|. a[i] is the time when person i first heard a clap.
 *   Print the minimum number of people who clapped, or -1 if the reports are impossible.
 *
 * Idea (compare neighbours):
 *   - Sound reaches a neighbour 1 unit later, so |a[i] - a[i+1]| > 1 is impossible.
 *   - If person i heard someone else's clap, it came through a neighbour who heard it at a[i] - 1.
 *     So i must have clapped iff no neighbour has the value a[i] - 1.
 *   - Everyone else can be silent: following smaller neighbours always leads to a clapper.
 *
 * Complexity: O(n) per test case.
 */

#include <cstdlib>
#include <iostream>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int i = 0; i < n; i++) std::cin >> a[i];

    for (int i = 0; i + 1 < n; i++) {
        if (std::abs(a[i] - a[i + 1]) > 1) {
            std::cout << -1 << '\n';
            return;
        }
    }

    int clappers = 0;
    for (int i = 0; i < n; i++) {
        bool fromLeft = i > 0 && a[i - 1] == a[i] - 1;
        bool fromRight = i + 1 < n && a[i + 1] == a[i] - 1;
        if (!fromLeft && !fromRight) {
            clappers++;   // nobody could have passed the sound on, so i clapped
        }
    }
    std::cout << clappers << '\n';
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
