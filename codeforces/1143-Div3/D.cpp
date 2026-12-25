/*
 * File:    D.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces Round 1143 (Div. 3) - Problem D
 *
 *   n frogs start on lily pads a[i] < 2^30 (repeats allowed). One move takes a frog from pad x to
 *   x + p, where p is the largest power of two dividing x. Find the minimum number of moves
 *   needed for all frogs to sit on different pads.
 *
 * Idea (greedy, smallest pad first):
 *   Frogs only move to larger pads, so once all smaller pads are settled, nobody else can land on
 *   the current one. With c frogs there, at most one can stay, and keeping one is never worse
 *   than sending all of them, so exactly c - 1 jump to the next pad.
 *
 * Complexity: O(n log n) per test case (every visited pad keeps a frog, so at most n pads).
 */

#include <iostream>
#include <map>

void solve() {
    int n;
    std::cin >> n;
    std::map<int, int> freq;   // pad -> number of frogs on it, smallest pad first
    for (int i = 0; i < n; i++) {
        int a;
        std::cin >> a;
        freq[a]++;
    }

    const int LIMIT = 1 << 30;   // every frog starts below this pad
    long long moves = 0;
    // Pads added inside the loop are always larger than the current one, so they are visited later.
    for (const auto& [pad, count] : freq) {
        if (pad == LIMIT) {
            // All larger pads are empty: (c-1) + (c-2) + ... + 1 moves. Using the formula
            // avoids pads 2^31, 2^32, ..., which would overflow.
            moves += 1LL * count * (count - 1) / 2;
            break;
        }
        if (count > 1) {
            int nextPad = pad + (pad & -pad);   // pad & -pad = lowest set bit
            freq[nextPad] += count - 1;
            moves += count - 1;
        }
    }
    std::cout << moves << '\n';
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
