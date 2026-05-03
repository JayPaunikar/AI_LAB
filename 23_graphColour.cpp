#include <iostream>
#include <vector>
using namespace std;

bool safe(int v,vector<vector<int>>&g,vector<int>&color,int c){
    for(int i=0;i<g.size();i++)
        if(g[v][i] && color[i]==c) return false;
    return true;
}

bool solve(int v,vector<vector<int>>&g,int m,vector<int>&color){
    if(v==g.size()){
        for(int i=0;i<color.size();i++)
            cout<<"Vertex "<<i<<" -> Color "<<color[i]<<endl;
        return true;
    }
    for(int c=1;c<=m;c++){
        if(safe(v,g,color,c)){
            color[v]=c;
            if(solve(v+1,g,m,color)) return true;
            color[v]=0;
        }
    }
    return false;
}

int main(){
    vector<vector<int>> g={
        {0,1,1,1},
        {1,0,1,0},
        {1,1,0,1},
        {1,0,1,0}
    };
    int m=3;
    vector<int> color(4,0);
    solve(0,g,m,color);
}