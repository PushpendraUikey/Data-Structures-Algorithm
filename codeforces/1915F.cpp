/*
 * File:    1915F.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces 1915F - Greetings
 *
 *   n people on a line; person i walks from a_i to b_i (a_i < b_i) at speed 1, all starting together.
 *   All 2n points are distinct. Two people greet when they are at the same point at the same time.
 *   Count the greetings.
 *
 * Idea (interval containment -> inversions):
 *   Same speed and same start time, so i can only catch j if j stops first while i is still walking:
 *   i and j greet  <=>  one interval contains the other (a_i < a_j and b_j < b_i).
 *   Sort by a. Then for every pair i < j we already have a_i < a_j, so they greet exactly when
 *   b_i > b_j, which is an INVERSION in the sequence of b's. Answer = number of inversions in b.
 *
 * Counting inversions with merge sort:
 *   Every inversion (x before y, x > y) is either inside the left half, inside the right half,
 *   or crossing (x in left, y in right). The recursive calls count the first two kinds and leave
 *   each half sorted. Sorting a half doesn't change crossing pairs: every left element still
 *   comes before every right element, so a crossing pair is an inversion iff left value > right value.
 *   With both halves sorted, one merge pass counts all crossing inversions (see mid - i + 1 below).
 *     e.g. [4, 1 | 3, 2] -> halves sorted [1, 4 | 2, 3]: crossing inversions (4,3), (4,2) = 2 either way.
 *
 * Complexity: O(n log n) per test case. The answer can reach n(n-1)/2, so it needs long long.
 */

#include <algorithm>
#include <iostream>
#include <vector>

// Counts inversions in arr[lo..hi] and leaves that range sorted. temp is scratch space of size n.
long long countinv(std::vector<int>& arr, std::vector<int>& temp, int lo, int hi) {
    if (lo >= hi) return 0;
    int mid = lo + (hi - lo) / 2;
    long long inv = 0;
    inv += countinv(arr, temp, lo, mid);       // inversions inside the left half
    inv += countinv(arr, temp, mid + 1, hi);   // inversions inside the right half

    // Merge the two sorted halves, counting crossing inversions.
    int i = lo;
    int j = mid + 1;
    int k = lo;
    while (i <= mid && j <= hi) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            // arr[j] is smaller than arr[i], and the left half is sorted, so it is smaller than
            // every remaining left element arr[i..mid]: that is (mid - i + 1) inversions.
            temp[k++] = arr[j++];
            inv += (mid - i + 1);
        }
    }
    while (i <= mid) {
        temp[k++] = arr[i++];
    }
    while (j <= hi) {
        temp[k++] = arr[j++];
    }
    for (int p = lo; p <= hi; p++) {
        arr[p] = temp[p];
    }
    return inv;
}

void solve() {
    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> v;   // (start a, end b) of each person
    v.reserve(n);
    std::vector<int> ends;                // end points in order of start point
    ends.reserve(n);
    std::vector<int> temp(n);

    for (int i = 0; i < n; i++) {
        int a, b;
        std::cin >> a >> b;
        v.emplace_back(a, b);
    }
    std::sort(v.begin(), v.end());        // sort by start point
    for (int i = 0; i < n; i++) {
        ends.push_back(v[i].second);
    }

    // Each inversion in ends = one interval containing another = one greeting.
    long long greetings = countinv(ends, temp, 0, n - 1);
    std::cout << greetings << "\n";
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
