#include <iostream>
#include <stack>
#include <vector>
using namespace std;

struct State {
    vector<int> board;
};

bool isSafe(vector<int> &board, int row, int col) {
    for (int i = 0; i < row; i++) {
        if (board[i] == col || abs(board[i] - col) == abs(i - row))
            return false;
    }
    return true;
}

void printBoard(vector<int> &board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i] == j) cout << "Q ";
            else cout << ". ";
        }
        cout << endl;
    }
    cout << "------" << endl;
}

void dfs() {
    stack<State> st;
    st.push({{}});

    while (!st.empty()) {
        State curr = st.top();
        st.pop();

        int row = curr.board.size();

        if (row == 8) {
            printBoard(curr.board);
            return;
        }

        for (int col = 0; col < 8; col++) {
            if (isSafe(curr.board, row, col)) {
                vector<int> nextBoard = curr.board;
                nextBoard.push_back(col);
                st.push({nextBoard});
            }
        }
    }
}

int main() {
    dfs();
    return 0;
}