#include <bits/stdc++.h>
using namespace std;

/*
There are two standard ways to check the Bipartite graph:
These two equivalent properties define biparite graphs:

1. 2-Colorable: Every vertex can be assigned one of two colors such that no two adjacent vertices share
    the same color.
2. No odd-length cycles: Graph contains no cycles of odd length.

All trees and even length cycles are bipartite.
*/
class Solution {
public:
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> color(n, -1);
        for(int i=0; i<n; i++) {
            if(color[i] == -1) {
                queue<int> q;
                q.push(i);
                color[i] = 0;
                while(!q.empty()) {
                    int u = q.front(); q.pop();
                    for(auto v: graph[u]) {
                        if(color[v] == -1) {
                            color[v] = 1 - color[u];
                            q.push(v);
                        } else if(color[v] == color[u]) {
                            return false;
                        }
                    }
                }
            }
        }
        return true;
    }
};