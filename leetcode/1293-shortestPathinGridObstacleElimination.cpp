#include <bits/stdc++.h>
using namespace std;


class Solution {
public:
    int shortestPath(vector<vector<int>>& grid, int k) {
        int m = grid.size();
        int n = grid[0].size();
        if(k >= m+n-3){
            return m+n-2;
        }
        vector<vector<vector<bool>>> visited(m, vector<vector<bool>>(n, vector<bool>(k+1, false)));

        queue<tuple<int,int,int,int>> q;
        q.push({0, 0, k, 0});
        visited[0][0][k] = true;

        int ry[4] = {-1, 0, 1, 0};
        int cx[4] = {0, 1, 0, -1};

        int minDist = INT_MAX;

        while(!q.empty()) {
            auto [y, x, rem, dist] = q.front(); q.pop();
            if(x == n-1 && y == m-1) {
                minDist = dist;
                break;
            }
    
            for(int i=0; i<4; i++) {
                int ny = y + ry[i];
                int nx = x + cx[i];

                if(ny >= 0 && nx >=0 && nx < n && ny < m) {
                    int nr = rem - grid[ny][nx];
                    if(nr >= 0 && !visited[ny][nx][nr]) {
                        visited[ny][nx][nr] = true; // mark visited before pushing to queue
                        q.push({ny, nx, nr, dist+1});

                    }
                }
            }
        }

        return minDist == INT_MAX ? -1 : minDist;
    }
};