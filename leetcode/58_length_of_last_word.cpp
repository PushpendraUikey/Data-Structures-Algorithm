#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int lengthOfLastWord(string s) {
        int len = s.length()-1;
        while(len >= 0 && s[len] == ' ') len--;
        int size = 0;
        while(len>=0 && s[len] != ' ') { len--; size++; }
        return size;
    }
};