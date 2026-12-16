/*
 * File:    C.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces Round 1137 (Div. 2) - Problem C
 *
 *   Given a permutation, a subarray is good if no other subarray has both the same length and
 *   the same minimum. Count the good subarrays.
 *
 * Idea:
 *   Values are distinct, so subarrays with the same minimum all contain the same position i.
 *   Count the good ones for each i and add them up. Let L, R = number of choices for the left
 *   and right end while a[i] stays the minimum.
 *     L > 1 and R > 1  ->  2 good: only the shortest and the longest. Any middle length can slide
 *                          by one step, so it appears at least twice.
 *     otherwise        ->  max(L, R) good: one end is fixed, so every length appears once.
 *   L and R come from the nearest smaller element on each side, found with a monotonic stack.
 *
 * Complexity: O(n) per test case (each index is pushed once and popped at most once).
 */

#include <algorithm>
#include <iostream>
#include <stack>

int n;
int a[200005];
int prevSmaller[200005];   // index of the nearest smaller element on the left, -1 if none
int nextSmaller[200005];   // index of the nearest smaller element on the right, n if none

void findPrevSmaller() {
    std::stack<int> st;    // indices, with values increasing from bottom to top
    st.push(-1);           // sentinel, never popped
    for (int i = 0; i < n; i++) {
        // A larger element before i can't be the answer for anything after i: i is closer and smaller.
        while (st.size() > 1 && a[st.top()] > a[i]) {
            st.pop();
        }
        prevSmaller[i] = st.top();
        st.push(i);
    }
}

// Same as above, scanning from the right.
void findNextSmaller() {
    std::stack<int> st;
    st.push(n);
    for (int i = n - 1; i >= 0; i--) {
        while (st.size() > 1 && a[st.top()] > a[i]) {
            st.pop();
        }
        nextSmaller[i] = st.top();
        st.push(i);
    }
}

void solve() {
    std::cin >> n;
    for (int i = 0; i < n; i++) std::cin >> a[i];
    findPrevSmaller();
    findNextSmaller();

    long long good = 0;   // up to n(n+1)/2, reached when the array is sorted
    for (int i = 0; i < n; i++) {
        int l = i - prevSmaller[i];
        int r = nextSmaller[i] - i;
        if (l > 1 && r > 1) {
            good += 2;
        } else {
            good += std::max(l, r);
        }
    }
    std::cout << good << "\n";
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
