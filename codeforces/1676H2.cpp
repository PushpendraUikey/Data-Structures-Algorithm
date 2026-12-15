/*
 * File:    1676H2.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces 1676H2 - Maximum Crossings (Hard Version)
 *
 *   Two parallel terminals have segments 1..n. Wire i goes from segment i on top to segment a_i
 *   on the bottom, and may touch any point of each segment. Find the maximum number of crossings.
 *
 * Idea:
 *   Take two wires i < j:
 *     a_i > a_j  ->  they always cross
 *     a_i = a_j  ->  same bottom segment, so the end points can be placed to make them cross
 *     a_i < a_j  ->  they never cross
 *   All the equal pairs can cross at once (within a segment, place the ends in reverse order).
 *   Answer = number of pairs i < j with a_i >= a_j: inversions that also count equal pairs.
 *   Count them with merge sort.
 *
 * Complexity: O(n log n) per test case. The answer can reach n(n-1)/2, so it needs long long.
 */

#include <iostream>
#include <vector>

// Counts pairs i < j with arr[i] >= arr[j] in arr[low..high] and leaves that range sorted.
long long inversion(std::vector<int>& arr, std::vector<int>& temp, int low, int high) {
    if (low >= high) return 0;
    int mid = low + (high - low) / 2;
    long long inv = 0;
    inv += inversion(arr, temp, low, mid);
    inv += inversion(arr, temp, mid + 1, high);

    int i = low;
    int j = mid + 1;
    int k = low;
    while (i <= mid && j <= high) {
        if (arr[i] < arr[j]) {   // strict <, so equal elements go to the else branch and are counted
            temp[k++] = arr[i++];
        } else {
            // arr[i..mid] are all >= arr[j], because the left half is sorted.
            temp[k++] = arr[j++];
            inv += (mid - i + 1);
        }
    }
    while (i <= mid) {
        temp[k++] = arr[i++];
    }
    while (j <= high) {
        temp[k++] = arr[j++];
    }
    for (int m = low; m <= high; m++) {
        arr[m] = temp[m];
    }
    return inv;
}

void solve() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    std::vector<int> temp(n);   // scratch space for merging
    for (int i = 0; i < n; i++) std::cin >> a[i];

    std::cout << inversion(a, temp, 0, n - 1) << '\n';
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
