#include <iostream> 
#include <vector>
#include <string>
#include <map>


void solve() {
    int n; std::cin >> n;
    std::string s; std::cin >> s;
    std::map<int, long long> prefixSumCount;

    std::vector<int> a(n+1, 0);
    prefixSumCount[0] = 1; // Initialize the count for prefix sum 0
    for(int i=0; i<n; i++) {
        a[i+1] = a[i] + (s[i] - '0');
        prefixSumCount[a[i+1] - (i+1)]++;
    }

    long long goodSubarrays = 0;

    for(const auto& [key, count] : prefixSumCount) {
        goodSubarrays += (count * (count - 1)) / 2; // count pair of indices with same prefix sum length diff.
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