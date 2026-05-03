#include <iostream>
#include <stack>
#include <set>
#include <vector>
#include <tuple>
using namespace std;

struct State {
    int mLeft, cLeft, boat;
    vector<State> path;
};

bool isValid(int mLeft, int cLeft, int mRight, int cRight) {
    if (mLeft < 0 || cLeft < 0 || mRight < 0 || cRight < 0) return false;
    if (mLeft > 0 && mLeft < cLeft) return false;
    if (mRight > 0 && mRight < cRight) return false;
    return true;
}

void dfs() {
    int totalM = 3, totalC = 3;
    stack<State> st;
    set<tuple<int,int,int>> visited;

    st.push({3, 3, 0, {{3,3,0}}});

    while (!st.empty()) {
        State curr = st.top();
        st.pop();

        int mLeft = curr.mLeft;
        int cLeft = curr.cLeft;
        int boat = curr.boat;
        int mRight = totalM - mLeft;
        int cRight = totalC - cLeft;

        if (visited.count({mLeft, cLeft, boat})) continue;
        visited.insert({mLeft, cLeft, boat});

        if (mLeft == 0 && cLeft == 0) {
            for (auto &s : curr.path)
                cout << "(" << s.mLeft << "," << s.cLeft << "," << s.boat << ")\n";
            return;
        }

        vector<pair<int,int>> moves = {
            {1,0},{2,0},{0,1},{0,2},{1,1}
        };

        for (auto &mv : moves) {
            int m = mv.first;
            int c = mv.second;

            int newMLeft = mLeft;
            int newCLeft = cLeft;
            int newBoat = boat;

            if (boat == 0) {
                newMLeft -= m;
                newCLeft -= c;
                newBoat = 1;
            } else {
                newMLeft += m;
                newCLeft += c;
                newBoat = 0;
            }

            int newMRight = totalM - newMLeft;
            int newCRight = totalC - newCLeft;

            if (isValid(newMLeft, newCLeft, newMRight, newCRight)) {
                vector<State> newPath = curr.path;
                newPath.push_back({newMLeft, newCLeft, newBoat});
                st.push({newMLeft, newCLeft, newBoat, newPath});
            }
        }
    }

    cout << "No solution\n";
}

int main() {
    dfs();
    return 0;
}