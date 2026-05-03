#include <iostream>
#include <queue>
#include <vector>
using namespace std;

struct Node {
    int x, y;
    vector<pair<int,int>> path;
};

int main() {
    vector<vector<int>> maze = {
        {1, 0, 1, 1},
        {1, 1, 1, 0},
        {0, 1, 0, 1},
        {1, 1, 1, 1}
    };

    int n = maze.size();
    int m = maze[0].size();

    vector<vector<bool>> visited(n, vector<bool>(m, false));
    queue<Node> q;

    if (maze[0][0] == 0) return 0;

    q.push({0, 0, {{0,0}}});
    visited[0][0] = true;

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    while (!q.empty()) {
        Node curr = q.front();
        q.pop();

        if (curr.x == n - 1 && curr.y == m - 1) {
            for (auto &p : curr.path)
                cout << "(" << p.first << "," << p.second << ")\n";
            return 0;
        }

        for (int i = 0; i < 4; i++) {
            int nx = curr.x + dx[i];
            int ny = curr.y + dy[i];

            if (nx >= 0 && nx < n && ny >= 0 && ny < m &&
                maze[nx][ny] == 1 && !visited[nx][ny]) {

                visited[nx][ny] = true;
                vector<pair<int,int>> newPath = curr.path;
                newPath.push_back({nx, ny});
                q.push({nx, ny, newPath});
            }
        }
    }

    cout << "No path found\n";
    return 0;
}