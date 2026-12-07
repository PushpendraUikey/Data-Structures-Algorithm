#include<iostream>
#include<algorithm>

int b[1005];
void solve() {
    int n;
    std::cin >> n;
    for(int i=0; i<n; i++) {
        std::cin >> b[i];
    }
    std::sort(b, b+n);
    for(int i=1; i<n; i++) {
        if(b[i] == b[i-1]) {
            std::cout << "YES\n";
            return;
        }
    }
    std::cout << "NO\n";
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