#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> a(n, vector<int>(m));
    for(int i=0; i<n; i++)
        for(int j=0; j<m; j++)
            cin >> a[i][j];
    
    int min_val = INT_MAX;
    int sum = 0;
    int neg_count = 0;
    for(int i=0; i<n; i++) {
        for(int j=0; j<m; j++) {
            int v = a[i][j];
            if(v < 0) {
                neg_count++;
                v = -v;
                sum += v;
            }else{
                sum += v;
            }
            min_val = min(min_val, v);
        }
    }
    if(neg_count&1) {
        sum -= 2*min_val;
    }
    cout << sum << "\n";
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