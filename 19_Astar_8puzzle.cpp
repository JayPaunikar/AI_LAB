#include <iostream>
#include <queue>
#include <vector>
#include <set>
using namespace std;

struct State{
    vector<vector<int>> b;
    int g,h,f;
    bool operator>(const State&o)const{return f>o.f;}
};

vector<vector<int>> goal={{1,2,3},{4,5,6},{7,8,0}};

int hval(vector<vector<int>>&b){
    int c=0;
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(b[i][j]!=0&&b[i][j]!=goal[i][j]) c++;
    return c;
}

string key(vector<vector<int>>&b){
    string s="";
    for(auto&r:b)for(int x:r)s+=to_string(x);
    return s;
}

pair<int,int> zero(vector<vector<int>>&b){
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(b[i][j]==0)return{i,j};
    return{-1,-1};
}

void print(vector<vector<int>>&b){
    for(auto&r:b){
        for(int x:r) cout<<x<<" ";
        cout<<endl;
    }
    cout<<"------\n";
}

void astar(vector<vector<int>> start){
    priority_queue<State,vector<State>,greater<State>> pq;
    set<string> vis;
    pq.push({start,0,hval(start),hval(start)});

    while(!pq.empty()){
        auto cur=pq.top(); pq.pop();
        if(vis.count(key(cur.b))) continue;
        vis.insert(key(cur.b));

        print(cur.b);

        if(cur.b==goal){
            cout<<"Goal Reached\n";
            return;
        }

        auto [x,y]=zero(cur.b);
        int dx[]={-1,1,0,0},dy[]={0,0,-1,1};

        for(int i=0;i<4;i++){
            int nx=x+dx[i],ny=y+dy[i];
            if(nx>=0&&nx<3&&ny>=0&&ny<3){
                auto nb=cur.b;
                swap(nb[x][y],nb[nx][ny]);
                if(!vis.count(key(nb))){
                    int g=cur.g+1;
                    int h=hval(nb);
                    pq.push({nb,g,h,g+h});
                }
            }
        }
    }
}

int main(){
    vector<vector<int>> s={{1,2,3},{4,0,6},{7,5,8}};
    astar(s);
}