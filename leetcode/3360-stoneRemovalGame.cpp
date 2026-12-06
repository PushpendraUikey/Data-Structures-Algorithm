#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool canAliceWin(int n) {
        bool Alice = false;
        int rem = 10;
        while(n>=rem){
            n -= rem;
            rem--;
            Alice = !Alice;
        }

        return Alice;
    }
};