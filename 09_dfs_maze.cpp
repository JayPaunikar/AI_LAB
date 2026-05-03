#include <iostream>
#include <stack>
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
    stack<Node> st;

    if (maze[0][0] == 0) return 0;

    st.push({0, 0, {{0,0}}});

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    while (!st.empty()) {
        Node curr = st.top();
        st.pop();

        if (visited[curr.x][curr.y]) continue;
        visited[curr.x][curr.y] = true;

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

                vector<pair<int,int>> newPath = curr.path;
                newPath.push_back({nx, ny});
                st.push({nx, ny, newPath});
            }
        }
    }

    cout << "No path found\n";
    return 0;
}