#include <bits/stdc++.h>
using namespace std;

/*
Analysis:
1. First I needed to figure out the constraints based on which
I derived the window on which elements need to be constant so that
all the elements for a particular slot are constant
2. In order to efficiently check if elements in a window are constant
used a prefix array that stores the length of elements that are constant
in the array starting from that index.
*/
int a[200005];
int pre[200005];
void solve() {
    int n, k;
    cin >> n >> k;
    for(int i=0; i<n; i++) {
        cin >> a[i];
        pre[i] = 0;
    }
    pre[n-1] = 1;
    for(int i=n-2; i>=0; i--) {
        if(a[i] == a[i+1]) {
            pre[i] = pre[i+1]+1;
        } else {
            pre[i] = 1;
        }
    }
    int cnt = 0;
    for(int i=1; i<=k; i++) {
        int windowleng = n-k+1;
        if(pre[i-1] >= windowleng) {
            cnt++;
        }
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