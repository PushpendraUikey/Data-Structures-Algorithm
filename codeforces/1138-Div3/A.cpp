#include <bits/stdc++.h>
using namespace std;

int arr[23];
int brr[23];

void solve() {
    int l, a, b;
    cin >> l >> a >> b;
    for(int i=0; i<23; i++) {
        arr[i] = 0;
        brr[i] = 0;
    }

    int ai = 0;
    int bi = 0;
    while(arr[ai] == 0) {
        arr[ai] = 1;
        ai = (ai + a) % l;
    }
    while(brr[bi] == 0) {
        brr[bi] = 1;
        bi = (bi + b) % l;
    }

    int cnt = 0;
    for(int i=0; i<l; i++) {
        if(arr[i] == 1 && brr[i] == 1) {
            cnt++;
        }
    }
    cout << cnt << "\n";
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