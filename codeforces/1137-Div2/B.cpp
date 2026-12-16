/*
 * File:    B.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces Round 1137 (Div. 2) - Problem B
 *
 *   Given an array a of length n and an integer k, count the positions i (1 <= i <= k) that hold
 *   the same number in every subsequence of a of length k.
 *
 * Idea:
 *   Slot i needs i-1 elements before it and k-i after it, so it can hold exactly the elements
 *   a[i..i+(n-k)]: a window of length n-k+1.
 *   The slot is fixed iff that whole window is constant. Precompute run[i] = number of equal
 *   elements in a row starting at i; the window is constant iff run[i] >= n-k+1.
 *
 * Complexity: O(n) per test case.
 */

#include <iostream>

int a[200005];
int run[200005];   // run[i] = length of the block of equal elements starting at i (going right)

void solve() {
    int n, k;
    std::cin >> n >> k;
    for (int i = 0; i < n; i++) {
        std::cin >> a[i];
    }

    // Right to left, because run[i] depends on run[i + 1].
    run[n - 1] = 1;
    for (int i = n - 2; i >= 0; i--) {
        if (a[i] == a[i + 1]) {
            run[i] = run[i + 1] + 1;
        } else {
            run[i] = 1;
        }
    }

    int window = n - k + 1;
    int cnt = 0;
    for (int i = 0; i < k; i++) {
        if (run[i] >= window) {
            cnt++;
        }
    }
    std::cout << cnt << '\n';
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
