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

class SolutionState {
    inline int state(int u, int p) {
        return 2*u + p;
    }
public:
    bool isBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<vector<int>> adj(2*n);
        for(int u=0; u<n; u++) {
            for(auto v: graph[u]) {
                int from = state(u, 0);
                int to = state(v, 1);
                adj[from].push_back(to);
                
                from = state(u, 1);
                to = state(v, 0);
                adj[from].push_back(to);
            }
        }

        vector<bool> reached(2*n, false);
        for(int s = 0; s<n; s++) {
            if(reached[state(s, 0)] || reached[state(s, 1)]) {
                continue;
            }
            queue<int> q;
            q.push(state(s, 0));
            reached[state(s, 0)] = true;
            while(!q.empty()) {
                int x = q.front(); q.pop();
                int u = x/2;
                int p = x%2;
                for(auto v: graph[u]) {
                    int nextState = state(v, 1-p);
                    if(reached[nextState]) {
                        continue;
                    }
                    reached[nextState] = true;
                    q.push(nextState);
                }
            }

            for(int u=0; u<n; u++) {
                if(reached[state(u, 0)] && reached[state(u, 1)]) {
                    return false;
                }
            }
        }
        return true;
    }
};