#include <iostream>
#include <vector>
#include <set>
#include <tuple>
using namespace std;

bool valid(int ml,int cl,int mr,int cr){
    if(ml<0||cl<0||mr<0||cr<0) return false;
    if(ml>0&&ml<cl) return false;
    if(mr>0&&mr<cr) return false;
    return true;
}

bool dls(int ml,int cl,int boat,int depth,int limit,
         set<tuple<int,int,int>>&vis,vector<tuple<int,int,int>>&path){
    if(depth>limit) return false;
    if(ml==0&&cl==0){
        path.push_back({ml,cl,boat});
        for(auto&s:path)
            cout<<"("<<get<0>(s)<<","<<get<1>(s)<<","<<get<2>(s)<<")\n";
        return true;
    }
    if(vis.count({ml,cl,boat})) return false;
    vis.insert({ml,cl,boat});
    path.push_back({ml,cl,boat});

    vector<pair<int,int>> moves={{1,0},{2,0},{0,1},{0,2},{1,1}};
    for(auto&m:moves){
        int nml=ml,ncl=cl,nb=boat;
        if(boat==0){ nml-=m.first; ncl-=m.second; nb=1; }
        else{ nml+=m.first; ncl+=m.second; nb=0; }
        int mr=3-nml,cr=3-ncl;
        if(valid(nml,ncl,mr,cr)){
            if(dls(nml,ncl,nb,depth+1,limit,vis,path)) return true;
        }
    }
    path.pop_back();
    return false;
}

int main(){
    set<tuple<int,int,int>> vis;
    vector<tuple<int,int,int>> path;
    if(!dls(3,3,0,0,3,vis,path))
        cout<<"No solution\n";
}