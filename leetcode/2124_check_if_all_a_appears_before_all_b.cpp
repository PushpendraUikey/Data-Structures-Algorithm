#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool checkString(string s) {
        int lasta = 0;
        int firstb = INT_MAX;

        for(int i=0; i<s.length(); i++) {
            if(s[i] == 'a'){
                lasta = i;
            }
            if(s[i] == 'b') {
                firstb = i;
            }
            if(firstb < lasta){
                return false;
            }
        }

        return true;
    }
};