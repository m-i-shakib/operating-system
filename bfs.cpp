#include <bits/stdc++.h>
using namespace std;
vector<int> adj[100];
vector<bool> visited;
void bfs(int root) {
  queue<int> q;
  visited[root] = true;
  q.push(root);
  while (!q.empty()) {
    int curr = q.front();
    q.pop();
    cout << curr << " ";
    for (int x : adj[curr]) {
      if (!visited[x]) {
        q.push(x);
        visited[x] = true;
      }
    }
  }
}
int main() {
  int nodes, edges;
  cin >> nodes >> edges;
  visited.resize(nodes + 1, false);
  for (int i = 1; i <= edges; i++) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }
  int source;
  cin >> source;
  bfs(source);
}
/*
5 
9
0 1
0 2
0 4
1 2
1 4
1 3
2 3
3 4
4 5
1
*/