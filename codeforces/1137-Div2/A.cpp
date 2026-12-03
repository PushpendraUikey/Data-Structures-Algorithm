#include <bits/stdc++.h>
using namespace std;


void solve() {
    long long x;
    cin >> x;
    int evencnt = 0;
    int oddcnt = 0;
    for(long long i=1; i<=(long long)floor(sqrt(x)); i++) {
        if(x % i == 0) {
            long long j = x / i;
            if(i & 1) {
                oddcnt++;
            }else {
                evencnt++;
            }
            if(j != i) {
                if(j & 1) {
                    oddcnt++;
                }else {
                    evencnt++;
                }
            }
        }
    }
    if(evencnt != oddcnt) {
        cout << "YES\n";
    } else {
        cout << "NO\n";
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