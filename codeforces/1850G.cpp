#include <iostream>
#include <map>
#include <vector>


void solve() {
    std::map<long long, long long> 
        freqX, freqY, freqD1, freqD2;
    int n; std::cin >> n;
    for(int i=0; i<n; i++) {
        long long x, y; std::cin >> x >> y;
        freqX[x]++;
        freqY[y]++;
        freqD1[x+y]++;
        freqD2[x-y]++;
    }
    long long ans = 0;
    for(const auto& [key, value] : freqX) {
        ans += (value * (value - 1));
    }
    for(const auto& [key, value] : freqY) {
        ans += (value * (value - 1));
    }
    for(const auto& [key, value] : freqD1) {
        ans += (value * (value - 1));
    }
    for(const auto& [key, value] : freqD2) {
        ans += (value * (value - 1));
    }

    std::cout << ans << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int tt;
    std::cin >> tt;
    while(tt--) solve();
}