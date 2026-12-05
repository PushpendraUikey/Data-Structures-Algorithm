#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<string> splitWordsBySeparator(vector<string>& words, char separator) {
        vector<string> ans;
        for(auto word: words) {
            int left = 0;
            int right = 0;
            while(right < word.length()) {
                if(word[right] == separator) {
                    if(left<right){
                        ans.push_back(word.substr(left, right-left));
                    }
                    left = right+1;
                }
                right++;
            }
            if(left < right){
                ans.push_back(word.substr(left, right-left));
            }
        }

        return ans;
    }
};