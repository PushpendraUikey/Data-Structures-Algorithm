#include <bits/stdc++.h>
using namespace std;

int a, x, k;
void solve() {
    cin >> a >> x >> k;

    long long m = k+1;
    long long budget = a - 1;
    long long maxL = 0;

    // cost of a block of length l: CL(l) = 2^l-1 - l*x
    auto CL = [&](long long lv){
        return ((1LL<<lv) - 1) - lv*x;
    };

    // What it costs to make one block one round longer
    auto costOfOneLonger = [&](long long lv){
        return (1LL<<lv) - x;
    };

    // L= the largest length such that m blocks of length L fit: m * CL(L) <= budget
    for(long long l=1; ; l++) {
        if(m * CL(l) > budget) {
            maxL = l-1;
            break;
        }
    }

    // r= how many of the m blocks can be made one longer with what's left:
    long long r = min(m-1, (budget - m * CL(maxL)) / costOfOneLonger(maxL));

    long long ans = a + (m * maxL + r) * x;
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