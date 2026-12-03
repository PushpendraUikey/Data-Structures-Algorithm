#include <bits/stdc++.h>
using namespace std;

class ProductOfNumbers {
    vector<int> data;
    int idx;
    bool iszero = false;
public:
    ProductOfNumbers() {
        data.reserve(40005);
        data.push_back(1);
        idx = 0;
    }
    
    void add(int num) {
        if(num==0) {
            data.clear();
            idx = 1;
            data.push_back(1);
            iszero = true;
            return;
        }
        data.push_back(num * data.back());
        idx++;
    }
    
    int getProduct(int k) {
        if(iszero && k>=idx) {
            return 0;
        }
        int pdt = 1;
        if(iszero) {
            pdt = data.back() / data[idx-k-1];
        } else {
            pdt = data.back()/data[idx-k];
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