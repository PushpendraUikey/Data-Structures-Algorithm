#include <iostream>
#include <algorithm>
#include <numeric>
#include <vector>

void solve() {
    int n; 
    long long c, d;
    std::cin >> n >> c >> d;
    std::vector<int> a(n);
    for(int i=0; i<n; i++) std::cin >> a[i];

    std::sort(a.begin(), a.end(), std::greater<int>());

    if(static_cast<long long>(a[0])*d < c){
        std::cout << "Impossible\n";
        return;
    }

    std::vector<long long> prefix(n+1,0);
    for(int i=1; i<=n; i++) prefix[i] = prefix[i-1]+a[i-1];

    if(prefix[std::min<long long>(n, d)] >= c){
        std::cout << "Infinity\n";
        return;
    }

    auto can = [&](long long k){
        long long period = k + 1;
        long long cycle = d / period;
        long long remain = d % period;
        long long total = cycle * prefix[std::min<long long>(n, period)]+
                          prefix[std::min<long long>(n, remain)];
        return total >= c;
    };

    long long lo=0, hi=d-1;
    while(lo<hi){
        long long mid = lo + (hi-lo+1)/2;
        if(can(mid)) lo=mid;
        else hi = mid-1;
    }
    std::cout << lo << '\n';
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