/*
 * File:    1760F.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces 1760F - Quests
 *
 *   n quests, quest i gives a_i coins. At most one quest per day, for d days. After doing a quest,
 *   you must wait k days before repeating it. Find the largest k that still allows >= c coins.
 *   Print "Impossible" if no k works, "Infinity" if every k works.
 *
 * Idea (binary search on k):
 *   For a fixed k, any k+1 consecutive days must use different quests, so the best plan is to
 *   repeat the top k+1 quests in a cycle of length k+1 (idle days if n < k+1).
 *   A larger k only adds restrictions, so the coins never increase with k -> binary search.
 *   - k = 0 (best quest every day) gives < c         ->  Impossible
 *   - never repeating a quest already gives >= c     ->  Infinity
 *
 * Complexity: O(n log n + log d) per test case.
 */

#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>

void solve() {
    int n;
    long long c, d;
    std::cin >> n >> c >> d;
    std::vector<int> a(n);
    for (int i = 0; i < n; i++) std::cin >> a[i];

    std::sort(a.begin(), a.end(), std::greater<int>());

    // k = 0: do the best quest every day.
    if (static_cast<long long>(a[0]) * d < c) {
        std::cout << "Impossible\n";
        return;
    }

    // prefix[i] = total of the i most valuable quests
    std::vector<long long> prefix(n + 1, 0);
    for (int i = 1; i <= n; i++) prefix[i] = prefix[i - 1] + a[i - 1];

    // Each quest done at most once.
    if (prefix[std::min<long long>(n, d)] >= c) {
        std::cout << "Infinity\n";
        return;
    }

    // Can we collect >= c coins with cooldown k?
    auto can = [&](long long k) {
        long long period = k + 1;
        long long cycle = d / period;    // full cycles
        long long remain = d % period;   // leftover days: take the best quests again
        long long total = cycle * prefix[std::min<long long>(n, period)] +
                          prefix[std::min<long long>(n, remain)];
        return total >= c;
    };

    // Largest k with can(k) true. can(0) is true here, because "Impossible" was ruled out.
    long long lo = 0, hi = d - 1;
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;   // round up, or lo = mid could loop forever
        if (can(mid)) lo = mid;
        else hi = mid - 1;
    }
    std::cout << lo << '\n';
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
