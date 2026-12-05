#include <bits/stdc++.h>
using namespace std;

void solve() {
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tt;
    cin >> tt;
    while(tt--) {
        solve();
    }
}