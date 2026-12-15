#include <iostream>
#include <vector>

long long inversion(std::vector<int>&arr, std::vector<int>&temp, int low, int high){
    if(low >= high) return 0;
    int mid = low + (high-low)/2;
    long long inv = 0;
    inv += inversion(arr, temp, low, mid);
    inv += inversion(arr, temp, mid+1, high);

    int i=low;
    int j=mid+1;
    int k=low;
    while(i<=mid && j<=high){
        if(arr[i] < arr[j]){
            temp[k++] = arr[i++];
        }
        else{
            // equal elements are also counted as inversions to maximize the crossings.
            temp[k++] = arr[j++];
            inv += (mid-i+1);
        }
    }
    while(i<=mid){
        temp[k++] = arr[i++];
    }
    while(j<=high){
        temp[k++] = arr[j++];
    }
    for(int m=low; m<=high; m++){
        arr[m] = temp[m];
    }
    return inv;
}
void solve() {
    int n; std::cin >> n;
    std::vector<int> a(n);
    std::vector<int> b(n);
    for(int i=0; i<n; i++) std::cin >> a[i];
    long long ans = inversion(a, b, 0, n-1);
    std::cout << ans << '\n';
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