#include <bits/stdc++.h>
using namespace std;
vector<int> adj[100];
bool visited[100];
void dfs(int node) {
    visited[node] = true;
    for (int neighbor : adj[node]) {
        if (!visited[neighbor])
            dfs(neighbor);
    }
}
int main() {
    int nodes, edges;
    cin >> nodes >> edges;
    for (int i = 0; i < edges; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    int components = 0;
    for (int i = 1; i <= nodes; i++) {
        if (!visited[i]) {
            dfs(i);
            components++;
        }
    }
    cout << "Number of components: " << components << endl;
}
/*
8 
7
1 2
1 3
2 4
1 4
3 4
2 5
6 7
*/