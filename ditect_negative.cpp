#include<bits/stdc++.h>
using namespace std;
int main(){
    int nodes,edges;
    cin>>nodes>>edges;
    vector<vector<int>>edgelist;
    for(int i=0;i<edges;i++){
        int u,v,w;
        cin>>u>>v>>w;
        edgelist.push_back({u,v,w});
    }
    vector<int>dist(nodes+1,INT_MAX);
    dist[1]=0;
    for(int i=1;i<=nodes-1;i++){
        for(int j=0;j<edges;j++){
            int u=edgelist[j][0];
            int v=edgelist[j][1];
            int w=edgelist[j][2];
            if(dist[u]!=INT_MAX && dist[u]+ w<dist[v]){
                dist[v]=dist[u]+w;
            }
        }
    }
    bool hasnegative=false;
    for(int j=0;j<edges;j++){
        int u=edgelist[j][0];
        int v=edgelist[j][1];
        int w=edgelist[j][2];
        if(dist[u]!=INT_MAX && dist[u]+ w<dist[v]){
            hasnegative=true;
            break;
        }
    }
    if(hasnegative){
        cout<<"Yes"<<endl;
    }else{
        cout<<"No"<<endl;
    }
}