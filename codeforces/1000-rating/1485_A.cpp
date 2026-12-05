#include <bits/stdc++.h>
using namespace std;

void solve() {
    long long a, b;
    cin >> a >> b;

    queue<tuple<long long, long long, long long>> q;
    q.push({a, b, 0});
    while(!q.empty()) {
        auto [x, y, steps] = q.front(); q.pop();
        if(x < y) {
            cout << steps+1 << "\n";
            return;
        }
        q.push({x/y, y, steps+1});
        q.push({x, y+1, steps+1});
    }
    cout << "-1\n";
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