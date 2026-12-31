/*
 * File:    3947-maxNoOfItemsForSaleII.cpp
 * Author:  Pushpendra Uikey
 * Problem: LeetCode 3947 - Maximum Number of Items From Sale II
 *
 *   items[i] = [factor, price], unlimited copies. Each purchased copy of i can give one free copy
 *   of another item j with factor_i | factor_j, and each pair (i, j) is used at most once.
 *   Maximize purchased + free copies with total cost <= budget.
 *
 * Idea (greedy):
 *   Let m_i = number of other items whose factor is a multiple of factor_i. Buying c copies of i
 *   gives c + min(c, m_i) items, so every purchased copy is one of two kinds:
 *     double: 2 items for price_i, at most m_i of them
 *     single: 1 item, unlimited, so always buy the cheapest one (price q)
 *   All doubles are worth the same, so take the cheapest first. One double costing p <= 2q is
 *   never worse than spending p on singles; once p > 2q, singles are at least as good.
 *   Spend whatever is left on singles.
 *
 * Complexity: O(n log n) time (harmonic sum + sorting), O(n) space.
 */

#include <algorithm>
#include <utility>
#include <vector>

class Solution {
public:
    int maximumSaleItems(std::vector<std::vector<int>>& items, int budget) {
        int n = items.size();
        std::vector<int> cnt(n + 1, 0);        // cnt[f] = number of items with factor f
        for (const auto& item : items) cnt[item[0]]++;

        // multiples[f] = number of items whose factor is a multiple of f
        // n/1 + n/2 + ... + n/n = O(n log n) steps
        std::vector<int> multiples(n + 1, 0);
        for (int f = 1; f <= n; f++) {
            for (int k = f; k <= n; k += f) multiples[f] += cnt[k];
        }

        std::vector<std::pair<int, int>> doubles;   // (price, how many doubles are available)
        for (const auto& item : items) {
            doubles.push_back({item[1], multiples[item[0]] - 1});   // -1: the item itself
        }
        std::sort(doubles.begin(), doubles.end());

        long long q = doubles[0].first;        // cheapest price, used for singles
        long long left = budget;
        long long total = 0;
        for (const auto& [price, avail] : doubles) {
            if (price > 2 * q) break;          // from here on, singles are at least as good
            long long take = std::min<long long>(avail, left / price);   // take them all at once
            total += 2 * take;
            left -= take * price;
        }
        total += left / q;
        return total;
    }
};
