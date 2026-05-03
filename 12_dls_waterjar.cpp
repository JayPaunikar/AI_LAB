#include <iostream>
#include <vector>
#include <set>
using namespace std;

struct State {
    int x, y;
    vector<pair<int,int>> path;
};

bool dls(int x, int y, int cap1, int cap2, int target, int depth, int limit,
         set<pair<int,int>> &visited, vector<pair<int,int>> &path) {
    if (depth > limit) return false;

    if (x == target || y == target) {
        path.push_back({x,y});
        for (auto &p : path)
            cout << "(" << p.first << "," << p.second << ")\n";
        return true;
    }

    if (visited.count({x,y})) return false;
    visited.insert({x,y});
    path.push_back({x,y});

    vector<pair<int,int>> nextStates;

    nextStates.push_back({cap1, y});
    nextStates.push_back({x, cap2});
    nextStates.push_back({0, y});
    nextStates.push_back({x, 0});

    int pour = min(x, cap2 - y);
    nextStates.push_back({x - pour, y + pour});

    pour = min(y, cap1 - x);
    nextStates.push_back({x + pour, y - pour});

    for (auto &ns : nextStates) {
        if (dls(ns.first, ns.second, cap1, cap2, target, depth + 1, limit, visited, path))
            return true;
    }

    path.pop_back();
    return false;
}

int main() {
    int cap1 = 4, cap2 = 3, target = 2, limit = 3;
    set<pair<int,int>> visited;
    vector<pair<int,int>> path;

    if (!dls(0, 0, cap1, cap2, target, 0, limit, visited, path))
        cout << "No solution within depth limit\n";

    return 0;
}