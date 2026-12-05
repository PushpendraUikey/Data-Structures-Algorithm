#include <bits/stdc++.h>
using namespace std;

bool prime(long long n) {
    if(n <= 1) return false;
    if(n <= 3) return true;
    if(n%2 == 0 || n%3 == 0) return false;
    for(long long i=5; i*i<=n; i+=6) {
        if(n % i == 0 || n % (i+2) == 0) return false;
    }
    return true;
}
void solve() {
    int d;
    cin >> d;
    long long first = 1 + d;
    while(prime(first) == false) {
        first++;
    }
    long long second = first + d;
    while(prime(second) == false) {
        second++;
    }

    long long ans = first * second;
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tt;
    cin >> tt;
    while(tt--) {
        solve();
    }
    return 0;
}