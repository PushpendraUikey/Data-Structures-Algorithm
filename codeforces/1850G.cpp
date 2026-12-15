/*
 * File:    1850G.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces 1850G - The Morning Star
 *
 *   Given n distinct points, place a compass on one and a star on another. The compass works only
 *   if the star is exactly in one of the 8 directions (N, NE, E, SE, S, SW, W, NW).
 *   Count the ways to place them.
 *
 * Idea:
 *   Two points are aligned iff they share a line of one of 4 types:
 *     vertical: same x,   horizontal: same y,   diagonals: same x + y  or  same x - y
 *   A line with v points gives v * (v - 1) ordered pairs (compass and star are different roles).
 *   Two distinct points share at most one of these lines, so no pair is counted twice.
 *
 * Complexity: O(n log n) per test case (std::map).
 */

#include <iostream>
#include <map>

void solve() {
    // key = line, value = number of points on it
    std::map<long long, long long> freqX, freqY, freqD1, freqD2;
    int n;
    std::cin >> n;
    for (int i = 0; i < n; i++) {
        long long x, y;
        std::cin >> x >> y;
        freqX[x]++;
        freqY[y]++;
        freqD1[x + y]++;
        freqD2[x - y]++;
    }

    long long ans = 0;
    for (const auto* freq : {&freqX, &freqY, &freqD1, &freqD2}) {   // pointers: avoid copying the maps
        for (const auto& [line, cnt] : *freq) {
            ans += cnt * (cnt - 1);   // ordered pairs on this line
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
