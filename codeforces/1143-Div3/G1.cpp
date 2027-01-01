/*
 * File:    G1.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces Round 1143 (Div. 3) - Problem G1
 *
 *   A leaf can be deleted if its value is strictly smaller than its neighbour's value.
 *   The bird protects one vertex from deletion. Count the choices that minimize the
 *   number of vertices left in the tree.
 *
 * Idea (leaf pruning):
 *   First prune the tree without protecting any vertex. Deleting an eligible leaf cannot
 *   prevent another eligible leaf from being deleted, so the order of deletions doesn't
 *   affect which vertices survive. Protecting a survivor allows the same deletions.
 *   Protecting any other vertex leaves at least that vertex and all the survivors.
 *
 * Complexity: O(n) time, O(n) space per test case. Each vertex enters the queue at most once.
 */

#include <iostream>
#include <queue>
#include <vector>

void solve() {
    int n;
    std::cin >> n;
    std::vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        std::cin >> a[i];
    }

    std::vector<int> degree(n + 1, 0);
    std::vector<std::vector<int>> adj(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v;
        std::cin >> u >> v;
        degree[u]++;
        degree[v]++;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    std::queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (degree[i] == 1) {
            q.push(i);
        }
    }

    int removed = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();

        // Any neighbour already removed had a smaller value than u, so it fails this check.
        for (auto v : adj[u]) {
            if (a[v] > a[u]) {
                removed++;
                degree[v]--;
                if (degree[v] == 1) {
                    q.push(v);
                }
            }
        }
    }
    std::cout << n - removed << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int tt;
    std::cin >> tt;
    while (tt--) {
        solve();
    }
    return 0;
}
