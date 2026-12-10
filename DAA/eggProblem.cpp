/*
 * @File:    eggProblem.cpp
 * @Author:  Pushpendra Uikey[github.com/pushpendrauikey]
 * @Topic:   Design and Analysis of Algorithms: Searching (exponential search)
 *
 * Problem:
 *   A building has infinitely many floors. There is a hidden floor h: an egg dropped from any
 *   floor <= h survives, and from any floor > h it breaks. Find h using only O(log h) drops.
 *   (Eggs are unlimited.)
 *
 * Idea (exponential / galloping search):
 *   The drop results are monotone: survive ... survive | break break ...
 *   Phase 1 (gallop): drop from floors 1, 2, 4, 8, ... until the egg breaks at some floor 2^j.
 *           2^(j-1) survived and 2^j broke, so h lies in [2^(j-1), 2^j - 1].
 *   Phase 2 (binary search) inside that range.
 *   Plain binary search is not possible directly: an infinite building has no upper bound,
 *   and guessing a huge one (e.g. 10^18) would cost ~60 drops even when h is tiny.
 *
 * Complexity:
 *   Phase 1: 2^(j-1) <= h, so about log2(h) drops.
 *   Phase 2: the range has 2^(j-1) <= h+1 floors, so about log2(h) drops.
 *   Total: about 2*log2(h) = O(log h) drops, O(1) extra space.
 *
 * Note:
 *   Floors are long long, so h must stay well below 2^62 (the doubling would overflow).
 *
 * Build: g++ -std=c++20 eggProblem.cpp -o egg   (std::bit_width in the tests needs C++20)
 */

#include <bit>          // std::bit_width (drop-count bound in the tests)
#include <cassert>      // assert
#include <functional>   // std::function
#include <iostream>     // std::cout

/**
 * @brief  Finds the highest floor from which an egg survives, using exponential search.
 * @param  breaks  the "drop" oracle: breaks(f) is true if an egg dropped from floor f breaks.
 *                 It must be monotone (false for every f <= h, true for every f > h).
 * @return h, the highest floor where the egg survives (0 if it already breaks at floor 1).
 */
long long highestSafeFloor(const std::function<bool(long long)>& breaks) {
    // Phase 1 (gallop): double the floor until the egg breaks.
    long long height = 1;
    while (!breaks(height)) {
        height = height * 2;
    }

    // Now 'height' broke and 'height/2' survived (or is floor 0, the ground),
    // so h is in [height/2, height - 1].
    long long down = height / 2;
    long long up = height;

    // Phase 2 (binary search). Invariant:
    //   every floor <  down survives,
    //   every floor >  up   breaks.
    while (down <= up) {
        long long req = down + (up - down) / 2;   // midpoint without overflow
        if (!breaks(req)) {
            down = req + 1;   // req survived, so everything <= req survives
        } else {
            up = req - 1;     // req broke, so everything >= req breaks
        }
    }

    // The loop ends with down == up + 1, so no unknown floor is left:
    //   ... survive [up] | [down] break ...
    // 'up' is the highest surviving floor. (The last probed floor 'req' is NOT
    // always the answer; it depends on whether the last drop survived.)
    return up;
}

/**
 * @brief  Checks highestSafeFloor() against many hidden values of h, and checks
 *         that the number of drops stays O(log h).
 *         Aborts with the failing line number if any assert fails.
 */
static void test() {
    // Runs the search with a hidden h, and returns {answer, number of drops used}.
    auto run = [](long long h) {
        long long drops = 0;
        auto breaks = [h, &drops](long long floor) {
            drops++;
            return floor > h;
        };
        long long answer = highestSafeFloor(breaks);
        return std::make_pair(answer, drops);
    };

    // The two traced examples: h = 5 (last drop survives), h = 1 (last drop breaks,
    // which is the case where returning 'req' was wrong).
    assert(run(5).first == 5);
    assert(run(1).first == 1);

    // Edge case: the egg breaks even at floor 1, so h = 0.
    assert(run(0).first == 0);

    // Powers of two and their neighbours (galloping lands exactly on, or just past, h).
    for (int k = 0; k < 40; k++) {
        long long p = 1LL << k;
        assert(run(p).first == p);
        assert(run(p - 1).first == p - 1);
        assert(run(p + 1).first == p + 1);
    }

    // The original hard-coded case: eggs break at floor >= 10^12.
    assert(run(999999999999LL).first == 999999999999LL);

    // Every h from 0 to 5000: correct answer, and drops <= 2*bit_width(h) + 3,
    // where bit_width(h) = floor(log2 h) + 1 for h >= 1. This checks O(log h).
    for (long long h = 0; h <= 5000; h++) {
        auto [answer, drops] = run(h);
        assert(answer == h);
        assert(drops <= 2LL * std::bit_width(static_cast<unsigned long long>(h)) + 3);
    }

    std::cout << "All tests passed.\n";
}

int main() {
    test();
    return 0;
}
