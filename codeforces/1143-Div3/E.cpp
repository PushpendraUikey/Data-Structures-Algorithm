/*
 * File:    E.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces Round 1143 (Div. 3) - Problem E
 *
 *   Commands act on two counters: 'S' swaps them; any other command reads x, adds it to the first
 *   counter and subtracts it from the second. Count the contiguous command segments that
 *   restore every starting pair (A, B).
 *
 * Idea (prefix states):
 *   After any prefix, the counters are
 *     (A + offset, B - offset)  if swapped is false
 *     (B + offset, A - offset)  if swapped is true
 *   so (swapped, offset) describes the whole prefix. The commands between two prefixes change
 *   nothing iff both prefixes have the same state, so count pairs of equal states.
 *
 * Complexity: O(n log n) time, O(n) space per test case.
 */

#include <iostream>
#include <map>

void solve() {
    int n;
    std::cin >> n;

    bool swapped = false;
    long long offset = 0;
    long long answer = 0;
    std::map<long long, int> freq[2];   // freq[swapped][offset] = prefixes seen with this state
    freq[0][0] = 1;                     // empty prefix

    for (int i = 0; i < n; i++) {
        char command;
        std::cin >> command;
        if (command == 'S') {
            swapped = !swapped;
            offset = -offset;   // (A + o, B - o) becomes (B - o, A + o)
        } else {
            long long x;
            std::cin >> x;
            offset += x;
        }

        int& seen = freq[swapped][offset];
        answer += seen;   // each earlier matching prefix gives one nonempty segment
        ++seen;
    }
    std::cout << answer << '\n';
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
