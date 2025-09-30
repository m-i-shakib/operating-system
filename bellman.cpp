#include<bits/stdc++.h>
using namespace std;
vector<pair<int,int>>adj;
vector<int>wei;
int n,e;
void bellman(int root){
    vector<int>dis(n+1,INT_MAX);
    dis[root]=0;
    for(int i=1;i<=n-1;i++){
        for(int j=0;j<e;j++){
            int u=adj[j].first;
            int v=adj[j].second;
            if(dis[u]==INT_MAX)
            continue;
            if((dis[u]+wei[j])<dis[v]){
                dis[v]=dis[u]+wei[j];
            }
        }
    }
    for(int i=1;i<=n;i++){
        if(dis[i]==INT_MAX)
        cout<<"INF"<<" ";
        else
        cout<<dis[i]<<" ";
    }
}
int main(){
    cin>>n>>e;
    adj.resize(e);
    wei.resize(e);
    for(int i=0;i<e;i++){
        int u,v,w;
        cin>>u>>v>>w;
        adj[i]={u,v};
        wei[i]=w;
    }
    bellman(1);
}
/*
7
10
1 2 6
1 3 5
1 4 5
2 5 -1
3 2 -2
3 5 1
4 3 -2
4 6 -1
5 7 3
6 7 3
*/