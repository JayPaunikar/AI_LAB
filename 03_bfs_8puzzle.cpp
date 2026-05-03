#include <iostream>
#include <queue>
#include <set>
#include <vector>
#include <string>
using namespace std;

string goal = "123456780";

string boardToString(const vector<vector<int>> &board) {
    string s = "";
    for (auto &row : board)
        for (int x : row)
            s += to_string(x);
    return s;
}

vector<vector<int>> stringToBoard(const string &s) {
    vector<vector<int>> board(3, vector<int>(3));
    int k = 0;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = s[k++] - '0';
    return board;
}

void printBoard(const string &s) {
    for (int i = 0; i < 9; i++) {
        cout << s[i] << " ";
        if ((i + 1) % 3 == 0) cout << endl;
    }
    cout << "------" << endl;
}

void bfs(vector<vector<int>> start) {
    queue<pair<string, vector<string>>> q;
    set<string> visited;

    string startStr = boardToString(start);
    q.push({startStr, {startStr}});

    while (!q.empty()) {
        auto curr = q.front();
        q.pop();

        string state = curr.first;
        vector<string> path = curr.second;

        if (visited.count(state)) continue;
        visited.insert(state);

        if (state == goal) {
            for (auto &s : path) printBoard(s);
            cout << "Goal reached\n";
            return;
        }

        int pos = state.find('0');
        int x = pos / 3;
        int y = pos % 3;

        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};

        for (int i = 0; i < 4; i++) {
            int nx = x + dx[i];
            int ny = y + dy[i];

            if (nx >= 0 && nx < 3 && ny >= 0 && ny < 3) {
                string newState = state;
                swap(newState[x * 3 + y], newState[nx * 3 + ny]);

                if (!visited.count(newState)) {
                    vector<string> newPath = path;
                    newPath.push_back(newState);
                    q.push({newState, newPath});
                }
            }
        }
    }

    cout << "No solution\n";
}

int main() {
    vector<vector<int>> start = {
        {1,2,3},
        {4,0,6},
        {7,5,8}
    };

    bfs(start);
    return 0;
}