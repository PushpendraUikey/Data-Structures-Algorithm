#include <iostream> 
#include <vector>
#include <string>


void solve() {
    int n; std::cin >> n;
    std::string s; std::cin >> s;

    std::vector<int> a(n+1, 0);
    for(int i=0; i<n; i++) {
        a[i+1] = a[i] + (s[i] - '0');
    }

    int goodSubarrays = 0;

    for(int i=0; i<n; i++) {
        for(int j=i; j<n; j++) {
            int sum = a[j+1] - a[i];
            int len = j - i + 1;
            if(sum == len) {
                goodSubarrays++;
            }
        }
    }

    std::cout << goodSubarrays << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int tt; std::cin >> tt;
    while(tt--) {
        solve();
    }
}