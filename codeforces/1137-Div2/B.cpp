#include <bits/stdc++.h>
using namespace std;

int a[200005];
void solve() {
    int n, k;
    cin >> n >> k;
    for(int i=0; i<n; i++) {
        cin >> a[i];
    }
    
    int cnt = 0;
    for(int i=1; i<=k; i++) {
        int windowb = i;
        int windowe = i + n-k;
        bool isEqual = true;
        for(int j=windowb; j<windowe; j++) {
            if(a[j] != a[j-1]) {
                isEqual = false;
                break;
            }
        }
        if(isEqual) cnt++;
    }

    cout << cnt << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while(t--) {
        solve();
    }
    return 0;
}