#include <iostream>
#include <stack>

int n;
int a[200005];
int left[200005];
int right[200005];
void nearestSmallerleft() {
    std::stack<int> st;
    st.push(-1);
    for(int i=0; i<n; i++) {
        while(st.size()>1 && a[st.top()]>a[i]) {
            st.pop();
        }
        left[i] = st.top();
        st.push(i);
    }
}
void nearestSmallerright() {
    std::stack<int> st;
    st.push(n);
    for(int i=n-1; i>=0; i--) {
        while(st.size()>1 && a[st.top()]>a[i]) {
            st.pop();
        }
        right[i] = st.top();
        st.push(i);
    }
}
void solve() {
    std::cin >> n;
    for(int i=0; i<n; i++) std::cin >> a[i];
    nearestSmallerleft();
    nearestSmallerright();

    long long subarrays = 0;

    for(int i=0; i<n; i++) {
        int l=i-left[i];
        int r=right[i]-i;
        if(l>1 && r>1) {
            subarrays += 2;
        }
        else {
            subarrays += std::max(l,r);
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