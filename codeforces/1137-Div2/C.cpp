#include <iostream>

int n;
int a[200005];
void solve() {
    std::cin >> n;
    for(int i=0; i<n; i++) std::cin >> a[i];

    long long subarrays = 0;

    for(int i=0; i<n; i++) {
        int l=1;
        int r=1;
        int j=i-1;
        int k=i+1;
        while(j>=0 && a[j]>=a[i]) {
            l++;
            j--;
        }
        while(k<n && a[k]>=a[i]) {
            r++;
            k++;
        }
        if(l>1 && r>1) {
            subarrays += 2;
        }
        else if(l>1 || r>1) {
            subarrays += std::max(l,r);
        }
        else {
            subarrays += 1;
        }
    }
    std::cout << subarrays << "\n";
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while(t--) {
        solve();
    }
    return 0;
}