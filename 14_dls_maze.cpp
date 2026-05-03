#include <iostream>
#include <vector>
using namespace std;

bool dls(int x,int y,vector<vector<int>>&maze,vector<vector<bool>>&vis,
         vector<pair<int,int>>&path,int depth,int limit){
    int n=maze.size(),m=maze[0].size();
    if(depth>limit) return false;
    if(x==n-1&&y==m-1){
        path.push_back({x,y});
        for(auto&p:path) cout<<"("<<p.first<<","<<p.second<<")\n";
        return true;
    }
    vis[x][y]=true;
    path.push_back({x,y});
    int dx[]={-1,1,0,0},dy[]={0,0,-1,1};
    for(int i=0;i<4;i++){
        int nx=x+dx[i],ny=y+dy[i];
        if(nx>=0&&nx<n&&ny>=0&&ny<m&&maze[nx][ny]==1&&!vis[nx][ny]){
            if(dls(nx,ny,maze,vis,path,depth+1,limit)) return true;
        }
    }
    path.pop_back();
    return false;
}

int main(){
    vector<vector<int>> maze={{1,0,1,1},{1,1,1,0},{0,1,0,1},{1,1,1,1}};
    vector<vector<bool>> vis(4,vector<bool>(4,false));
    vector<pair<int,int>> path;
    if(!dls(0,0,maze,vis,path,0,3))
        cout<<"No path\n";
}