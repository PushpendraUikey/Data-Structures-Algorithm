#include <bits/stdc++.h>
using namespace std;

class ProductOfNumbers {
    vector<int> data;
public:
    ProductOfNumbers() {
        
    }
    
    void add(int num) {
        data.push_back(num);
    }
    
    int getProduct(int k) {
        int n = data.size();
        int pdt = 1;
        for(int i=n-1; i>=n-k; i--) {
            pdt *= data[i];
        }
        return pdt;
    }
};

/**
 * Your ProductOfNumbers object will be instantiated and called as such:
 * ProductOfNumbers* obj = new ProductOfNumbers();
 * obj->add(num);
 * int param_2 = obj->getProduct(k);
 */