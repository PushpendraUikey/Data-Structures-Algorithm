#include <bits/stdc++.h>
using namespace std;


void solve() {
    long long x;
    cin >> x;
    if(x%2LL == 0 && x % 4LL != 0) {
        cout << "NO\n";
    } else {
        cout << "YES\n";
    }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tt;
    cin >> tt;
    while(tt--){
        solve();
    }
}