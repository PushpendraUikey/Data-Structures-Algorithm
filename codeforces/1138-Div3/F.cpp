#include <bits/stdc++.h>
using namespace std;

int n;
int m;

int state(int u, int c) {
    return 2*u + c - 1;
}

bool dfs(int u, vector<vector<pair<int,int>>>& graph, vector<bool>& visited, vector<bool>& removed) {
    visited[u] = true;
    bool hasCycle = false;
    if(!removed[state(u, 1)] || !removed[state(u, 2)]) {
        hasCycle = true;
    }
    for(auto [v, c]: graph[u]) {
        if(!visited[v]) {
            bool res = dfs(v, graph, visited, removed);
            if(res) {
                hasCycle = true;
            }
        }
    }

    return hasCycle;
}
void solve(){
    cin >> n >> m;
    vector<int> stateIndeg(2*n+3, 0);
    vector<vector<int>> stateAdj(2*n+3);
    vector<vector<pair<int,int>>> graph(n+1);
    queue<int> sq;

    for(int i=0; i<m; i++) {
        int u, v, c;
        cin >> u >> v >> c;
        graph[u].push_back({v, c});
        graph[v].push_back({u, c});
        int from = state(u, 3 - c);
        int to = state(v, c);
        stateAdj[from].push_back(to);
        stateIndeg[to]++;

        from = state(v, 3 - c);
        to = state(u, c);
        stateAdj[from].push_back(to);
        stateIndeg[to]++;
    }

    for(int i=1; i<=2*n+1; i++) {
        if(stateIndeg[i] == 0) {
            sq.push(i);
        }
    }
    vector<bool> removed(2*n+2, false);
    while(!sq.empty()) {
        int u = sq.front();
        removed[u] = true;
        sq.pop();
        for(int v: stateAdj[u]) {
            stateIndeg[v]--;
            if(stateIndeg[v] == 0) {
                sq.push(v);
            }
        }
    }

    vector<bool> seen(n+1, false);
    int count = 0;
    for(int i=1; i<=n; i++) {
        if(seen[i]) continue;
        seen[i] = true;
        bool hasCycle = dfs(i, graph, seen, removed);
        if(hasCycle) {
            count++;
        }
    }
    cout << count << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int tt;
    cin >> tt;
    while(tt--) {
        solve();
    }
}