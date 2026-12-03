#include <bits/stdc++.h>
using namespace std;

class Solution2 {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> indeg(numCourses, 0);
        for(int i=0; i<prerequisites.size(); i++) {
            int a = prerequisites[i][0];
            int b = prerequisites[i][1];
            adj[b].push_back(a);
            indeg[a]++;
        }

        queue<int> q;
        int removedCount = 0;
        for(int i=0; i<numCourses; i++) {
            if(indeg[i]==0){
                q.push(i);
                removedCount++;
            }
        }

        while(!q.empty()) {
            int u = q.front(); q.pop();
            for(auto v: adj[u]) {
                indeg[v]--;
                if(indeg[v]==0){
                    removedCount++;
                    q.push(v);
                }
            }
        }

        return removedCount == numCourses;
    }
};


class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> adj(numCourses);
        vector<int> indeg(numCourses, 0);
        for(int i=0; i<prerequisites.size(); i++) {
            int a = prerequisites[i][0];
            int b = prerequisites[i][1];
            adj[b].push_back(a);
            indeg[a]++;
        }

        queue<int> q;
        vector<bool> removed(numCourses, false);
        for(int i=0; i<numCourses; i++) {
            if(indeg[i]==0){
                q.push(i);
                removed[i] = true;
            }
        }

        while(!q.empty()) {
            int u = q.front(); q.pop();
            for(auto v: adj[u]) {
                indeg[v]--;
                if(indeg[v]==0){
                    removed[v] = true;
                    q.push(v);
                }
            }
        }

        for(int i=0; i<numCourses; i++) {
            // Cycle exists, can't take the courses in cycle
            if(!removed[i]){
                return false;
            }
        }

        return true;
    }
};