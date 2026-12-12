/*
 * File:    goodPairs.cpp
 * Author:  Pushpendra Uikey
 * Topic:   Design and Analysis of Algorithms: Counting / closed-form formulas
 *
 * Problem:
 *   Given integers n and k, a pair (x, y) is GOOD if 0 <= x <= y <= n and k divides (y - x).
 *   Count the good pairs, modulo 10^9 + 7.
 *
 * Two ways to count without listing the pairs:
 *   1. By difference: y - x must be d = 0, k, 2k, ..., qk where q = floor(n/k).
 *        For a fixed d, x can be 0..n-d, so there are (n + 1 - d) pairs.
 *        Total = sum_{j=0..q} (n + 1 - jk) = (q+1)(n+1) - k*q(q+1)/2
 *              = (q+1) * (2(n+1) - kq) / 2
 *   2. By residue: k divides (y - x)  <=>  x and y have the same remainder mod k.
 *        The n+1 numbers 0..n split into k residue groups: r = (n+1) % k groups have
 *        d+1 members and k-r groups have d members, where d = (n+1) / k.
 *        A group of size s gives C(s,2) pairs with x < y. Add the n+1 pairs with x == y.
 *
 *   Example n = 5, k = 2: differences 0, 2, 4 give 6 + 4 + 2 = 12 pairs.
 *     By residue: {0,2,4} and {1,3,5} give C(3,2) + C(3,2) = 6, plus 6 pairs with x == y = 12.
 *
 * Complexity: brute force O(n^2); both formulas O(1).
 *
 * Note:
 *   The formulas use long long throughout and are exact for 0 <= n <= 2*10^9, because
 *   (q+1)*(2(n+1) - kq) <= 2(n+1)^2 must fit in long long before the division by 2.
 *
 * Build: g++ -std=c++17 goodPairs.cpp -o goodPairs
 */

#include <cassert>     // assert
#include <iostream>    // std::cout
#include <random>      // std::mt19937_64 (random tests)

constexpr long long MOD = 1000000007LL;

/**
 * @brief  Brute-force reference: checks every pair (x, y) with 0 <= x <= y <= n.
 * @param  n  upper bound of the range, n >= 0 (keep it small: O(n^2))
 * @param  k  the divisor, k >= 1
 * @return number of good pairs, modulo 10^9 + 7
 */
long long countGoodPairsBrute(long long n, long long k) {
    long long count = 0;
    for (long long x = 0; x <= n; x++) {
        for (long long y = x; y <= n; y++) {
            if ((y - x) % k == 0) count++;
        }
    }
    return count % MOD;
}

/**
 * @brief  Counts good pairs by summing over the allowed differences d = 0, k, ..., qk.
 * @param  n  upper bound of the range, 0 <= n <= 2*10^9
 * @param  k  the divisor, k >= 1
 * @return number of good pairs, modulo 10^9 + 7
 */
long long countGoodPairsByDifference(long long n, long long k) {
    long long q = n / k;   // largest j with jk <= n

    // (q+1) terms of an arithmetic series (n+1), (n+1-k), ..., (n+1-qk):
    //   sum = (number of terms) * (first + last) / 2
    // The product is always even (it is twice an integer sum), so the division is exact.
    long long total = (q + 1) * (2 * (n + 1) - k * q) / 2;
    return total % MOD;
}

/**
 * @brief  Number of ways to choose 2 items out of s, modulo 10^9 + 7.
 * @param  s  group size, 0 <= s <= 2*10^9 + 1
 * @return C(s, 2) = s(s-1)/2 mod 10^9 + 7
 */
static long long choose2(long long s) {
    return (s * (s - 1) / 2) % MOD;   // s(s-1) <= ~4e18, fits in long long
}

/**
 * @brief  Counts good pairs by grouping 0..n by remainder mod k (same remainder <=> k | y-x).
 * @param  n  upper bound of the range, 0 <= n <= 2*10^9
 * @param  k  the divisor, k >= 1
 * @return number of good pairs, modulo 10^9 + 7
 */
long long countGoodPairsByResidue(long long n, long long k) {
    long long elems = n + 1;      // the numbers 0, 1, ..., n
    long long d = elems / k;      // every residue group has at least d members
    long long r = elems % k;      // the first r groups have one extra member (d + 1)

    long long ans = elems % MOD;                          // pairs with x == y
    ans = (ans + (r % MOD) * choose2(d + 1)) % MOD;       // r groups of size d+1
    ans = (ans + ((k - r) % MOD) * choose2(d)) % MOD;     // k-r groups of size d
    return ans;
}

/**
 * @brief  Checks all three counting methods against each other on small inputs, and the two
 *         formulas against each other on large inputs. Aborts on the first failing assert.
 */
static void test() {
    // The worked example from the header.
    assert(countGoodPairsBrute(5, 2) == 12);
    assert(countGoodPairsByDifference(5, 2) == 12);
    assert(countGoodPairsByResidue(5, 2) == 12);

    // Edge cases.
    assert(countGoodPairsByDifference(0, 1) == 1);    // only (0, 0)
    assert(countGoodPairsByResidue(0, 1) == 1);
    assert(countGoodPairsByDifference(4, 1) == 15);   // k = 1: every pair, C(5,2) + 5 = 15
    assert(countGoodPairsByResidue(4, 1) == 15);
    assert(countGoodPairsByDifference(4, 10) == 5);   // k > n: only x == y
    assert(countGoodPairsByResidue(4, 10) == 5);

    // Exhaustive: every n in [0, 60] and k in [1, 70], all three must agree.
    for (long long n = 0; n <= 60; n++) {
        for (long long k = 1; k <= 70; k++) {
            long long expected = countGoodPairsBrute(n, k);
            assert(countGoodPairsByDifference(n, k) == expected);
            assert(countGoodPairsByResidue(n, k) == expected);
        }
    }

    // Large inputs (brute force is too slow here): the two independent formulas must agree.
    // Includes the extremes n = 2*10^9 with k = 1 (the largest intermediate product).
    assert(countGoodPairsByDifference(2000000000LL, 1) == countGoodPairsByResidue(2000000000LL, 1));
    std::mt19937_64 rng(2026);
    for (int t = 0; t < 100000; t++) {
        long long n = rng() % 2000000001LL;
        long long k = 1 + rng() % (t % 2 ? 1000 : 3000000000LL);   // small and huge k
        assert(countGoodPairsByDifference(n, k) == countGoodPairsByResidue(n, k));
    }

    std::cout << "All tests passed.\n";
}

int main() {
    test();
    return 0;
}
