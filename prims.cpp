#include<bits/stdc++.h>
using namespace std;
int main() {
    int V, E;
    cin >> V >> E;
    vector<pair<int, int>> adj[100]; 
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    vector<bool> vis(V + 1, false);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    int total = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [w, u] = pq.top(); pq.pop();
        if (vis[u]) continue;
        vis[u] = true;
        total += w;
        for (auto [v, wt] : adj[u]) {
            if (!vis[v]) {
                pq.push({wt, v});
            }
        }
    }
    cout << "Total weight of MST: " << total << endl;
}
/*
7 9
1 2 28
1 6 10
2 3 16
2 7 14
3 4 12
4 5 22
4 7 18
5 6 25
5 7 24
*/