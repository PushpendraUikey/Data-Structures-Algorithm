#include <bits/stdc++.h>
using namespace std;

void solve1() {
    string a, b;
    cin >> a >> b;
    int m = a.length();
    int n = b.length();
    
    queue<tuple<string, string, int>> q;
    q.push({a, b, 0});

    while(!q.empty()) {
        auto [x, y, steps] = q.front(); q.pop();
        if(x == y) {
            cout << steps << "\n";
            return;
        }
        if(x.length() > 0){
            q.push({x.substr(0, x.length()-1), y, steps+1});
            q.push({x.substr(1), y, steps+1});
        }
        if(y.length() > 0){
            q.push({x, y.substr(0, y.length()-1), steps+1});
            q.push({x, y.substr(1), steps+1});
        }
    }
    cout << -1 << "\n";
}

void solve() {
    string a, b;
    cin >> a >> b;
    int m = a.length();
    int n = b.length();
    int ans = m + n;
    for(int win=1; win<=min(m,n); win++) {
        for(int i=0; i<=m-win; i++) {
            bool found = false;
            string sub_a = a.substr(i, win);
            for(int j=0; j<=n-win; j++) {
                string sub_b = b.substr(j, win);
                if(sub_a == sub_b) {
                    ans = m + n - 2*win;
                    found = true;
                    break; // search larger window
                }
            }
            if(found) break; // search larger window
        }
    }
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
}