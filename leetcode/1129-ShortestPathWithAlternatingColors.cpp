#include <bits/stdc++.h>
using namespace std;

class Solution {
    inline int encode(int u, int c){
        return 2*u + c;
    }
public:
    vector<int> shortestAlternatingPaths(int n, vector<vector<int>>& redEdges, vector<vector<int>>& blueEdges) {
        vector<int> ans(n, -1);
        vector<vector<int>> graphstate(2*n);

        // Let me assume blue = 0 red = 1;
        for(int i=0; i<redEdges.size(); i++) {
            int a = redEdges[i][0]; 
            int b = redEdges[i][1];
            int from = encode(a, 0);
            int to = encode(b, 1);
            graphstate[from].push_back(to);
        }

        for(int i=0; i<blueEdges.size(); i++) {
            int u = blueEdges[i][0];
            int v = blueEdges[i][1];
            int from = encode(u, 1);
            int to = encode(v, 0);
            graphstate[from].push_back(to);
        }

        vector<bool> visited(2*n, false);
        vector<int> dist(2*n, -1);
        queue<int> q;
        q.push(0);  visited[0] = true;
        q.push(1);  visited[1] = true;
        dist[0] = 0;
        dist[1] = 0;

        while(!q.empty()) {
            int u = q.front(); q.pop();

            for(auto v: graphstate[u]) {
                if(!visited[v]) {
                    visited[v] = true;
                    dist[v] = dist[u]+1;
                    q.push(v);
                }
            }
        }

        for(int i=0; i<n; i++) {
            int d1 = dist[encode(i, 0)];
            int d2 = dist[encode(i, 1)];
            if(d1 == -1 && d2 == -1) {
                ans[i] = -1;
            }
            else if(d2 == -1) {
                ans[i] = d1;
            }
            else if(d1 == -1) {
                ans[i] = d2;
            }
            else {
                ans[i] = min(d1, d2);
            }
        }
        
        return ans;
    }
};
