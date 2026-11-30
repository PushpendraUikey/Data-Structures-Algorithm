#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n; 
    string s;
    cin >> n >> s;

    if(n&1) {
        cout << "NO\n";
        return;
    }
    
    int cnt1 = 0;
    int cnt2 = 0;
    for(int i=0; i<n; i+=2) {
        if(s[i] == '0' && s[i+1] == '1') {
            cnt1++;
        } else if(s[i] == '1' && s[i+1] == '0') {
            cnt2++;
        }else{
            break;
        }
    }

    if(cnt1 == n/2 || cnt2 == n/2) {
        cout << "NO\n";
    } else {
        cout << "YES\n";
    }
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