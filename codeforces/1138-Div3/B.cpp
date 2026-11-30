#include <bits/stdc++.h>
using namespace std;

int arr[200005];
void solve() {
    int n, k, p;
    cin >> n >> k >> p;
    for(int i=0; i<n; i++) cin >> arr[i];

    sort(arr, arr+n);
    long long ans = 0;
    int idx = 0;

    while(idx < n) {
        long long total = 0;
        int tidx = idx;
        int i = 0;
        for(i=0; i<k && tidx < n; i++) {
            total += arr[tidx];
            tidx++;
        }
        if(total > p || i < k) {
            for( ;idx < n; idx++) {
                ans += arr[idx];
            }
            break;
        }else{
            ans += p;
        }
        idx = tidx;
    }

    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tt;
    cin >> tt;
    while(tt--) {
        solve();
    }
}