#include <iostream>
#include <queue>
#include <set>
#include <vector>
using namespace std;

struct State {
    int x, y;
    vector<pair<int,int>> path;
};

void bfs(int cap1, int cap2, int target) {
    queue<State> q;
    set<pair<int,int>> visited;

    q.push({0, 0, {{0,0}}});

    while (!q.empty()) {
        State curr = q.front();
        q.pop();

        if (visited.count({curr.x, curr.y})) continue;
        visited.insert({curr.x, curr.y});

        if (curr.x == target || curr.y == target) {
            for (auto &p : curr.path)
                cout << "(" << p.first << "," << p.second << ")\n";
            return;
        }

        vector<pair<int,int>> nextStates;

        nextStates.push_back({cap1, curr.y});
        nextStates.push_back({curr.x, cap2});
        nextStates.push_back({0, curr.y});
        nextStates.push_back({curr.x, 0});

        int pour = min(curr.x, cap2 - curr.y);
        nextStates.push_back({curr.x - pour, curr.y + pour});

        pour = min(curr.y, cap1 - curr.x);
        nextStates.push_back({curr.x + pour, curr.y - pour});

        for (auto &ns : nextStates) {
            if (!visited.count(ns)) {
                vector<pair<int,int>> newPath = curr.path;
                newPath.push_back(ns);
                q.push({ns.first, ns.second, newPath});
            }
        }
    }

    cout << "No solution\n";
}

int main() {
    int cap1 = 4, cap2 = 3, target = 2;
    bfs(cap1, cap2, target);
    return 0;
}