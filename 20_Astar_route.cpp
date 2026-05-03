#include <iostream>
#include <queue>
#include <vector>
using namespace std;

struct Node{
    int v,g,h,f;
    bool operator>(const Node&o)const{return f>o.f;}
};

int main(){
    int n=5;
    vector<vector<pair<int,int>>> g(n);
    g[0]={{1,2},{2,4}};
    g[1]={{3,7}};
    g[2]={{3,1}};
    g[3]={{4,3}};
    vector<int> h={7,6,2,1,0};

    priority_queue<Node,vector<Node>,greater<Node>> pq;
    vector<bool> vis(n,false);
    vector<int> parent(n,-1);

    pq.push({0,0,h[0],h[0]});

    while(!pq.empty()){
        auto cur=pq.top(); pq.pop();
        if(vis[cur.v]) continue;
        vis[cur.v]=true;

        if(cur.v==4) break;

        for(auto &e:g[cur.v]){
            int nv=e.first,w=e.second;
            if(!vis[nv]){
                parent[nv]=cur.v;
                int ng=cur.g+w;
                pq.push({nv,ng,h[nv],ng+h[nv]});
            }
        }
    }

    vector<int> path;
    for(int v=4;v!=-1;v=parent[v]) path.push_back(v);

    cout<<"Path: ";
    for(int i=path.size()-1;i>=0;i--) cout<<path[i]<<" ";
}