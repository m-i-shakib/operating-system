#include<bits/stdc++.h>
using namespace std;
vector<vector<int>>a;
int v,e;
void floyd(){
    for(int k=1;k<=v;k++){
        for(int i=1;i<=v;i++){
            for(int j=1;j<=v;j++){
                if(a[i][k]==INT_MAX||a[k][j]==INT_MAX)
                continue;
                a[i][j]=min(a[i][j],a[i][k]+a[k][j]);
            }
        }
    }
    for(int i=1;i<=v;i++){
        for(int j=1;j<=v;j++){
            if(a[i][j]==INT_MAX)
            cout<<"INF";
            else
            cout<<a[i][j]<<" ";
        }
        cout<<endl;
    }
}
int main(){
    cin>>v>>e;
    a.resize(v+1,vector<int>(v+1,INT_MAX));
    for(int i=1;i<=v;i++){
        a[i][i]=0;
    }
    for(int i=0;i<e;i++){
        int u,v,w;
        cin>>u>>v>>w;
        a[u][v]=min(a[u][v],w);
    }
    floyd();
}
/*
4
7
1 2 3
1 4 7
2 1 8
2 3 2
3 1 5
3 4 1
4 1 2
*/