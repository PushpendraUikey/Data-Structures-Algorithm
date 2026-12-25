/*
 * File:    B.cpp
 * Author:  Pushpendra Uikey
 * Problem: Codeforces Round 1143 (Div. 3) - Problem B
 *
 *   Given n layers of width m ('#' = brick, '.' = empty), stack all of them in any order without
 *   shifting or flipping. The wall is stable if every brick above the bottom layer has a brick
 *   directly below it. Can a stable wall be built?
 *
 * Idea (sort by number of bricks):
 *   In a stable wall, the bricks of each layer are a subset of the bricks of the layer below it,
 *   so the brick count never decreases going down. Two layers with equal counts can only be
 *   adjacent if they are identical, so their order doesn't matter.
 *   Sorting by brick count is therefore the only order worth checking.
 *
 * Complexity: O(n * m * log n) per test case (each comparison counts bricks in O(m)).
 */

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int countBricks(const std::string& layer) {
    return std::count(layer.begin(), layer.end(), '#');
}

void solve() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::string> layers(n);
    for (int i = 0; i < n; i++) std::cin >> layers[i];

    // Fewest bricks first: layers[0] is the top, layers[n - 1] is the bottom.
    std::sort(layers.begin(), layers.end(), [](const std::string& a, const std::string& b) {
        return countBricks(a) < countBricks(b);
    });

    for (int i = 1; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (layers[i - 1][j] == '#' && layers[i][j] == '.') {   // brick with nothing below it
                std::cout << "NO\n";
                return;
            }
        }
    }
    std::cout << "YES\n";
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
