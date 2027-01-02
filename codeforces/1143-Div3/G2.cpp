/*
 * File:    G2.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces Round 1143 (Div. 3) - Problem G2
 *
 *   A leaf can be deleted if its value is strictly smaller than its neighbour's value.
 *   For each vertex r, find the minimum number of vertices left if the bird protects r.
 *
 * Idea (leaf pruning, then reverse order):
 *   Prune the tree as in G1. Whenever a leaf u is deleted, record its only neighbour v.
 *   Protecting any survivor allows all the same deletions, so its answer is n - removed.
 *   Protecting u also keeps v alive because u has a smaller value than v. The rest of
 *   the tree can be pruned as if v were protected, so f[u] = f[v] + 1.
 *   Process the deletions backwards so f[v] is known before computing f[u].
 *
 * Complexity: O(n) time, O(n) space per test case.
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

    std::vector<std::pair<int, int>> deleted_edges;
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
                deleted_edges.push_back({u, v});
                if (degree[v] == 1) {
                    q.push(v);
                }
            }
        }
    }

    std::vector<int> f(n + 1, n - removed);   // base case for surviving vertices
    for (int i = deleted_edges.size() - 1; i >= 0; i--) {
        int u = deleted_edges[i].first;
        int v = deleted_edges[i].second;
        f[u] = f[v] + 1;
    }

    for (int i = 1; i <= n; i++) {
        std::cout << f[i] << ' ';
    }
    std::cout << '\n';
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
