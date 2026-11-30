#include <bits/stdc++.h>
using namespace std;

int n = 0;
int a[200005];  // prices at shops on left side
int b[200005];  // prices at shops on right side

int optimal(bool sunnyLeft, int i) {
    if( i == n ) {
        return 0;
    }
    if(sunnyLeft) {
        // Decide's to purchase
        int purchase = optimal(true, i+1);
        int skip = optimal(false, i+1);
        purchase += a[i]-b[i];
        if(purchase > skip) {
            return purchase;
        } else {
            return skip;
        }
    }else {
        // Decide's to purchase
        int purchase = optimal(false, i+1);
        int skip = optimal(true, i+1);
        purchase += b[i]-a[i];
        if(purchase < skip) {
            return purchase;
        } else {
            return skip;
        }
    }
}
long long moreOptimal() {
    long long nextSunny = 0;
    long long nextAubrey = 0;
    long long currSunny = 0;
    long long currAubrey = 0;
    for(int i=n-1; i>=0; i--) {
        currSunny = max(nextSunny + a[i]-b[i], nextAubrey);
        currAubrey = min(nextAubrey + b[i]-a[i], nextSunny);
        nextSunny = currSunny;
        nextAubrey = currAubrey;
    }
    return currSunny;
}
void solve() {
    cin >> n;
    for(int i=0; i<n; i++) cin >> a[i];
    for(int i=0; i<n; i++) cin >> b[i];

    // vector<vector<long long>> dp(n+1, vector<long long>(2, 0));
    // long long d = 0;
    // for(int i=n-1; i>=0; i--) {
    //     dp[i][0] = max(dp[i+1][0] + a[i]-b[i], dp[i+1][1]);
    //     dp[i][1] = min(dp[i+1][1] + b[i]-a[i], dp[i+1][0]);
    // }

    // d = dp[0][0];
    long long d = moreOptimal();

    if( d > 0 ) cout << "Sunny\n";
    else if( d < 0 ) cout << "Aubrey\n";
    else cout << "Draw\n";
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