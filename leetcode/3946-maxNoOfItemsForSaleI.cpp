#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int nitems = items.size();
        vector<pair<int, int>> value(nitems);
        int minCost = INT_MAX;

        for(int i=0; i<nitems; i++) {
            int cf = items[i][0];
            int cp = items[i][1];
            int factors = 1;
            for(int j=0; j<nitems; j++){
                if(i!=j && items[j][0]%cf == 0){
                    factors++;
                }
            }
            minCost = min(minCost, cp);
            value[i] = {factors, cp};
        }

        // 0-1 Knapsack DP: max total val of first copies with cost at most budget
        vector<int> dp(budget+1, 0);
        for(int i=0; i<nitems; i++) {
            int cost = value[i].second;
            int factor = value[i].first;
            for(int j=budget; j>=cost; j--) {
                dp[j] = max(dp[j], dp[j-cost] + factor);
            }
        }
        int answer = 0;
        for(int j=0; j<=budget; j++) {
            answer = max(answer, dp[j] + (budget - j) / minCost); // add remaining budget as single items
        }

        return answer;
    }
};