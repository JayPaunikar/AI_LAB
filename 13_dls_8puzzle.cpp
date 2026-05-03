#include <iostream>
#include <vector>
#include <set>
#include <string>
using namespace std;

string goal = "123456780";

bool dls(string state, int depth, int limit, set<string> &visited, vector<string> &path) {
    if (depth > limit) return false;
    if (state == goal) {
        path.push_back(state);
        for (auto &s : path) {
            for (int i = 0; i < 9; i++) {
                cout << s[i] << " ";
                if ((i+1)%3==0) cout << endl;
            }
            cout << "------\n";
        }
        return true;
    }
    if (visited.count(state)) return false;
    visited.insert(state);
    path.push_back(state);

    int pos = state.find('0');
    int x = pos/3, y = pos%3;
    int dx[] = {-1,1,0,0};
    int dy[] = {0,0,-1,1};

    for (int i=0;i<4;i++) {
        int nx=x+dx[i], ny=y+dy[i];
        if (nx>=0&&nx<3&&ny>=0&&ny<3) {
            string ns=state;
            swap(ns[x*3+y], ns[nx*3+ny]);
            if (dls(ns, depth+1, limit, visited, path)) return true;
        }
    }
    path.pop_back();
    return false;
}

int main() {
    string start="123406758";
    set<string> visited;
    vector<string> path;
    if (!dls(start,0,3,visited,path))
        cout<<"No solution\n";
    return 0;
}