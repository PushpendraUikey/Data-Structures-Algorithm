#include <iostream>
#include <vector>
#include <algorithm>

void solve() {
    int n;
    std::cin >> n;
    std::vector<std::pair<int,int>> v;
    v.reserve(n);

    for(int i=0;i<n;i++){
        int a, b;
        std::cin >> a >> b;
        v.emplace_back(a, b);
    }
    std::sort(v.begin(), v.end());
    int greetings = 0;
    for(int i=0; i<n; i++) {
        for(int j=i+1; j<n; j++) {
            if(v[j].second < v[i].second) {
                greetings++;
            }
        }
    }
    std::cout << greetings << "\n";
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int tt;
    std::cin >> tt;
    while(tt--) {
        solve();
    }
}