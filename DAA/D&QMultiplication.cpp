/*
 * File:    D&QMultiplication.cpp
 * Author:  Pushpendra Uikey
 * Topic:   Design and Analysis of Algorithms: Divide and Conquer
 *
 * Problem:
 *   Multiply two non-negative integers x and y faster than the schoolbook O(n^2) method,
 *   where n is the number of bits.
 *
 * Idea (Karatsuba, 1960):
 *   Split both numbers at the SAME bit position m:
 *       x = x1 * 2^m + x0,     y = y1 * 2^m + y0
 *   Then
 *       x*y = x1y1 * 2^(2m) + (x1y0 + x0y1) * 2^m + x0y0
 *   The middle term needs no separate multiplications:
 *       x1y0 + x0y1 = (x1 + x0)(y1 + y0) - x1y1 - x0y0
 *   So only 3 half-size multiplications are needed instead of 4.
 *
 * Complexity:
 *   T(n) = 3T(n/2) + O(n)  =>  O(n^log2(3)) ~ O(n^1.585)
 *   (vs. 4T(n/2) + O(n) => O(n^2) for the plain split)
 *
 * Note:
 *   On 64-bit integers this is SLOWER than the hardware `x * y`; it only demonstrates the
 *   algorithm. Karatsuba pays off for big integers stored as digit arrays.
 *   The product must fit in 64 bits, so inputs are limited to < 2^32 in the tests.
 *
 * Build: g++ -std=c++20 "D&QMultiplication.cpp" -o mult   (std::bit_width needs C++20)
 */

#include <algorithm>   // std::max
#include <bit>         // std::bit_width
#include <cassert>     // assert
#include <iostream>    // std::cout
#include <random>      // std::mt19937_64 (random tests)

using ull = unsigned long long;

/**
 * @brief  Multiplies two non-negative integers using Karatsuba's divide-and-conquer method.
 * @param  x  first factor
 * @param  y  second factor
 * @return x * y (correct only if the true product fits in 64 bits)
 */
ull multiply(ull x, ull y) {
    // n = number of bits of the larger operand (std::bit_width(0) == 0).
    int sizex = std::bit_width(x), sizey = std::bit_width(y);
    int n = std::max(sizex, sizey);

    // Base case: 0- or 1-bit numbers, so the product is trivially x*y.
    if (n <= 1) {
        return x * y;
    }

    // Divide: split BOTH numbers at the same position m.
    // High half = x >> m, low half = the bottom m bits (mask of m ones).
    int m = n / 2;
    ull mask = (1ULL << m) - 1;
    ull xleft = x >> m, xright = x & mask;
    ull yleft = y >> m, yright = y & mask;

    // Conquer: only 3 recursive multiplications.
    ull p1 = multiply(xleft, yleft);                     // high * high
    ull p2 = multiply(xright, yright);                   // low  * low
    ull p3 = multiply(xleft + xright, yleft + yright);   // (high+low) * (high+low)

    // Combine: the middle term must use the UNSHIFTED p1 and p2.
    // middle = x1y0 + x0y1 >= 0, so the unsigned subtraction never underflows.
    ull middle = p3 - p1 - p2;

    return (p1 << (2 * m)) + (middle << m) + p2;
}

/**
 * @brief  Checks multiply() on worked examples, edge cases and random inputs.
 *         Aborts with the failing line number if any assert fails.
 */
static void test() {
    // Worked examples from the derivation.
    assert(multiply(21, 43) == 903ULL);
    assert(multiply(1234, 5678) == 7006652ULL);
    assert(multiply(13, 13) == 169ULL);

    // Zero and one.
    assert(multiply(0, 0) == 0ULL);
    assert(multiply(0, 12345) == 0ULL);
    assert(multiply(1, 12345) == 12345ULL);

    // Powers of two and all-ones numbers (bit patterns at the split boundaries).
    assert(multiply(1ULL << 16, 1ULL << 15) == (1ULL << 31));
    assert(multiply(255, 255) == 65025ULL);

    // Very different bit-widths (catches splitting x and y at different points).
    assert(multiply(3, 4294967295ULL) == 3ULL * 4294967295ULL);

    // Largest inputs whose product still fits in 64 bits.
    assert(multiply(4294967295ULL, 4294967295ULL) == 4294967295ULL * 4294967295ULL);

    // Random inputs with random bit-widths 0..32, compared with hardware multiplication.
    // Fixed seed, so any failure is reproducible.
    std::mt19937_64 rng(2026);
    for (int t = 0; t < 100000; t++) {
        int bx = rng() % 33, by = rng() % 33;
        ull x = bx ? (rng() >> (64 - bx)) : 0;
        ull y = by ? (rng() >> (64 - by)) : 0;
        assert(multiply(x, y) == x * y);
    }

    std::cout << "All tests passed.\n";
}

int main() {
    test();
    return 0;
}
