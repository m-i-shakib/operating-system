#include<bits/stdc++.h>
using namespace std;
vector<pair<int,int>> adj[100];
int n;
void dijkstra(int root) {
    vector<int> a(n+1, INT_MAX);
    a[root] = 0;
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    pq.push({0, root});
    while(!pq.empty()) {
        auto p = pq.top();
        pq.pop();
        int d = p.first;
        int v = p.second;
        if(d > a[v])
            continue; 
        for(auto x : adj[v]) {
            int newa = a[v] + x.second;
            if(newa < a[x.first]) {
                a[x.first] = newa;
                pq.push({newa, x.first});
            }
        }
    }
    
    for(int i = 1; i <= n; i++) {
        cout<< a[i] <<" ";
    }
}
int main() {
    int edges;
    cin >> n >> edges;
    
    for(int i = 1; i <= edges; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    
    dijkstra(1);
    return 0;
}
/*
6
8
1 2 2
1 3 4
2 3 1
2 4 7
3 5 3
5 4 2
5 6 5
4 6 1
*/