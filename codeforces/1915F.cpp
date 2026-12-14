#include <iostream>
#include <vector>
#include <algorithm>

long long countinv(std::vector<int>&arr, std::vector<int>&temp, int lo, int hi) {
    if(lo >= hi) return 0;
    int mid = lo + (hi-lo)/2;
    long long inv = 0;
    inv += countinv(arr, temp, lo, mid);
    inv += countinv(arr, temp, mid+1, hi);

    int i=lo;
    int j=mid+1;
    int k=lo;

    while(i<=mid && j<=hi){
        if(arr[i] <= arr[j]){
            temp[k++] = arr[i++];
        }else{
            temp[k++] = arr[j++];
            inv += (mid - i + 1);
        }
    }
    while(i<=mid){
        temp[k++] = arr[i++];
    }
    while(j<=hi){
        temp[k++] = arr[j++];
    }
    for(int i=lo; i<=hi; i++) {
        arr[i] = temp[i];
    }
    return inv;
}

void solve() {
    int n;
    std::cin >> n;
    std::vector<std::pair<int,int>> v;
    v.reserve(n);
    std::vector<int> b;
    b.reserve(n);
    std::vector<int> temp(n);

    for(int i=0;i<n;i++){
        int a, b;
        std::cin >> a >> b;
        v.emplace_back(a, b);
    }
    std::sort(v.begin(), v.end());
    for(int i=0;i<n;i++){
        b.push_back(v[i].second);
    }

    long long greetings = countinv(b, temp, 0, n-1);
    std::cout << greetings << "\n";
}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int tt;
    std::cin >> tt;
    while(tt--) {
        solve();
    }
}