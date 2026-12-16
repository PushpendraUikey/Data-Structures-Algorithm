/*
 * File:    A.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces Round 1137 (Div. 2) - Problem A
 *
 *   There is one card for every divisor of x. Two players take turns removing a card, Artem first.
 *   Each removed card must have the opposite parity to the one removed just before it.
 *   The player who can't move loses. Does Artem win with optimal play?
 *
 * Idea:
 *   Let E, O = number of even and odd divisors. After the first move the parities are forced.
 *     E != O  ->  Artem starts with the larger group: 2 * min(E, O) + 1 moves, he moves last and wins
 *     E == O  ->  exactly 2 * E moves, the second player moves last, Artem loses
 *   Write x = 2^k * m with m odd. Every divisor is 2^j * e with 0 <= j <= k and e | m, so
 *     O = (divisors of m),  E = k * O
 *   E == O only when k = 1: x is divisible by 2 but not by 4, i.e. x % 4 == 2.
 *
 * Complexity: O(1) per test case.
 */

#include <iostream>

void solve() {
    long long x;   // up to 10^18
    std::cin >> x;
    if (x % 4 == 2) {
        std::cout << "NO\n";
    } else {
        std::cout << "YES\n";
    }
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
