/*
 * File:    exponentiation.cpp
 * Author:  Pushpendra Uikey
 * Topic:   Design and Analysis of Algorithms: Divide and Conquer (fast exponentiation)
 *
 * Problem:
 *   Compute base^exp (exp >= 0) with O(log exp) multiplications instead of the naive O(exp).
 *
 * Three equivalent ideas, each O(log exp):
 *   1. Square the base (recursive):   a^k = (a^2)^(k/2)        * (a if k is odd)
 *   2. Halve and reuse (recursive):   a^k = (a^(k/2))^2        * (a if k is odd)
 *        a^(k/2) must be computed ONCE and squared. Computing it twice gives
 *        T(k) = 2T(k/2) + 1 = O(k), which is no better than the naive loop.
 *   3. Binary digits (iterative):     13 = 1101b, so a^13 = a^8 * a^4 * a^1.
 *        Walk the bits of k from the lowest, squaring the base each step, and multiply it into
 *        the answer whenever the bit is 1. At most 2 multiplications per bit = O(log k).
 *
 * Complexity: O(log exp) multiplications for every version.
 *             Space O(log exp) for the recursive ones (call stack), O(1) for the iterative ones.
 *
 * Note:
 *   Without a modulus, the result must fit in long long. In competitive programming the
 *   modular version (powerMod) is the one that is normally used.
 *
 * Build: g++ -std=c++17 exponentiation.cpp -o expo
 */

#include <cassert>     // assert
#include <iostream>    // std::cout
#include <random>      // std::mt19937 (random tests)

/**
 * @brief  Computes base^exp by squaring the base: a^k = (a^2)^(k/2) [* a if k is odd].
 * @param  base  the number to raise
 * @param  exp   the exponent, exp >= 0
 * @return base^exp (must fit in long long)
 */
long long powerSquareBase(long long base, long long exp) {
    if (exp == 0) return 1;
    if (exp == 1) return base;

    // One squaring of the base halves the exponent.
    long long result = powerSquareBase(base * base, exp / 2);
    if (exp & 1) {
        result *= base;   // the odd exponent leaves one extra factor of base
    }
    return result;
}

/**
 * @brief  Computes base^exp by halving the exponent: a^k = (a^(k/2))^2 [* a if k is odd].
 * @param  base  the number to raise
 * @param  exp   the exponent, exp >= 0
 * @return base^exp (must fit in long long)
 */
long long powerHalveExp(long long base, long long exp) {
    if (exp == 0) return 1;
    if (exp == 1) return base;

    // Compute the half power ONCE and reuse it. Two separate calls would give O(exp).
    long long half = powerHalveExp(base, exp / 2);
    long long result = half * half;
    if (exp & 1) {
        result *= base;
    }
    return result;
}

/**
 * @brief  Computes base^exp iteratively from the binary digits of exp.
 * @param  base  the number to raise
 * @param  exp   the exponent, exp >= 0
 * @return base^exp (must fit in long long)
 */
long long powerBinary(long long base, long long exp) {
    long long result = 1;
    // Invariant: result * base^exp == (original base)^(original exp)
    while (exp > 0) {
        if (exp & 1) {
            result *= base;   // this bit is 1: include the current power base^(2^i)
        }
        exp >>= 1;
        if (exp > 0) {
            // Square only if another bit is left. Squaring after the last bit would compute an
            // unused larger power, which can overflow (UB) even when the result itself fits.
            base *= base;
        }
    }
    return result;
}

/**
 * @brief  Computes (base^exp) mod m with the binary method. This is the competitive-programming version.
 * @param  base  any integer (negative values are allowed)
 * @param  exp   the exponent, exp >= 0
 * @param  m     the modulus, 1 <= m <= 2^31, so (m-1)^2 fits in long long
 * @return base^exp mod m, in the range [0, m-1]
 */
long long powerMod(long long base, long long exp, long long m) {
    // Normalise base into [0, m-1]. In C++, % of a negative number is negative.
    base %= m;
    if (base < 0) base += m;

    long long result = 1 % m;   // '1 % m' makes m == 1 return 0
    while (exp > 0) {
        if (exp & 1) {
            result = result * base % m;
        }
        base = base * base % m;   // safe here: everything stays below m, so nothing overflows
        exp >>= 1;
    }
    return result;
}

/**
 * @brief  Naive O(exp) reference used by the tests: multiplies base exp times.
 * @param  base  the number to raise
 * @param  exp   the exponent, exp >= 0
 * @return base^exp (must fit in long long)
 */
static long long powerNaive(long long base, long long exp) {
    long long result = 1;
    for (long long i = 0; i < exp; i++) result *= base;
    return result;
}

/**
 * @brief  Checks all four power functions on examples, edge cases, and against the naive
 *         reference. Aborts with the failing line number if any assert fails.
 */
static void test() {
    // The traced example: 13 = 1101 in binary.
    assert(powerBinary(2, 13) == 8192);
    assert(powerSquareBase(2, 13) == 8192);
    assert(powerHalveExp(2, 13) == 8192);

    // Edge cases: exponent 0 and 1, base 0, 1, -1.
    assert(powerBinary(7, 0) == 1 && powerSquareBase(7, 0) == 1 && powerHalveExp(7, 0) == 1);
    assert(powerBinary(0, 0) == 1);           // convention: 0^0 = 1
    assert(powerBinary(0, 5) == 0);
    assert(powerBinary(-1, 1000001) == -1);
    assert(powerHalveExp(-1, 1000000) == 1);

    // Largest values that still fit in long long (a squaring after the last bit would overflow).
    assert(powerBinary(2, 62) == (1LL << 62));
    assert(powerBinary(3, 39) == 4052555153018976267LL);
    assert(powerSquareBase(3, 39) == 4052555153018976267LL);
    assert(powerHalveExp(3, 39) == 4052555153018976267LL);

    // Exhaustive check against the naive loop for every |base| <= 9 and exp <= 19
    // (9^19 ~ 1.35e18 still fits in long long).
    for (long long base = -9; base <= 9; base++) {
        for (long long exp = 0; exp <= 19; exp++) {
            long long expected = powerNaive(base, exp);
            assert(powerBinary(base, exp) == expected);
            assert(powerSquareBase(base, exp) == expected);
            assert(powerHalveExp(base, exp) == expected);
        }
    }

    // Modular version: small examples, negative base, m == 1, Fermat's little theorem.
    const long long MOD = 1000000007;
    assert(powerMod(2, 10, 1000) == 24);           // 1024 mod 1000
    assert(powerMod(-2, 3, 5) == 2);               // -8 mod 5 = 2, not -3
    assert(powerMod(12345, 0, 1) == 0);            // everything is 0 mod 1
    assert(powerMod(123456789, MOD - 1, MOD) == 1); // a^(p-1) = 1 mod p for prime p
    assert(powerMod(2, 1000000000000000000LL, MOD) == powerMod(powerMod(2, 1000000000LL, MOD), 1000000000LL, MOD));

    // Random check of powerMod against a naive modular loop. Fixed seed, so failures are reproducible.
    std::mt19937 rng(2026);
    for (int t = 0; t < 2000; t++) {
        long long base = static_cast<long long>(rng() % 2000001) - 1000000;
        long long exp = rng() % 300;
        long long m = 1 + rng() % MOD;
        long long expected = 1 % m, b = ((base % m) + m) % m;
        for (long long i = 0; i < exp; i++) expected = expected * b % m;
        assert(powerMod(base, exp, m) == expected);
    }

    std::cout << "All tests passed.\n";
}

int main() {
    test();
    return 0;
}
