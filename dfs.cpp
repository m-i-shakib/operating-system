#include<bits/stdc++.h>
using namespace std;
vector<int> adj[100];
vector<bool> visited;
void dfs(int root) {
    visited[root] = true;
    cout << root << " ";
    for(int x : adj[root]) {
        if(!visited[x]) {
            dfs(x);
        }
    }
}
int main() {
    int nodes, edges;
    cin >> nodes>> edges;
    visited.resize(nodes + 1, false);
    for(int i = 1; i <= edges; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    int source;
    cin >> source;
    dfs(source);
}