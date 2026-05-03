#include <iostream>
#include <limits>
using namespace std;

char board[3][3] = {
    {'1','2','3'},
    {'4','5','6'},
    {'7','8','9'}
};

void display() {
    cout << endl;
    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            cout << board[i][j];
            if(j<2) cout << " | ";
        }
        cout << endl;
        if(i<2) cout << "---------\n";
    }
    cout << endl;
}

bool isMovesLeft() {
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            if(board[i][j] != 'X' && board[i][j] != 'O')
                return true;
    return false;
}

int evaluate() {
    for(int i=0;i<3;i++){
        if(board[i][0]==board[i][1] && board[i][1]==board[i][2]){
            if(board[i][0]=='O') return 10;
            if(board[i][0]=='X') return -10;
        }
    }
    for(int j=0;j<3;j++){
        if(board[0][j]==board[1][j] && board[1][j]==board[2][j]){
            if(board[0][j]=='O') return 10;
            if(board[0][j]=='X') return -10;
        }
    }
    if(board[0][0]==board[1][1] && board[1][1]==board[2][2]){
        if(board[0][0]=='O') return 10;
        if(board[0][0]=='X') return -10;
    }
    if(board[0][2]==board[1][1] && board[1][1]==board[2][0]){
        if(board[0][2]=='O') return 10;
        if(board[0][2]=='X') return -10;
    }
    return 0;
}

int minimax(bool isMax) {
    int score = evaluate();
    if(score == 10 || score == -10) return score;
    if(!isMovesLeft()) return 0;

    if(isMax){
        int best = -1000;
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(board[i][j] != 'X' && board[i][j] != 'O'){
                    char temp = board[i][j];
                    board[i][j] = 'O';
                    best = max(best, minimax(false));
                    board[i][j] = temp;
                }
            }
        }
        return best;
    } else {
        int best = 1000;
        for(int i=0;i<3;i++){
            for(int j=0;j<3;j++){
                if(board[i][j] != 'X' && board[i][j] != 'O'){
                    char temp = board[i][j];
                    board[i][j] = 'X';
                    best = min(best, minimax(true));
                    board[i][j] = temp;
                }
            }
        }
        return best;
    }
}

pair<int,int> findBestMove() {
    int bestVal = -1000;
    pair<int,int> bestMove = {-1,-1};

    for(int i=0;i<3;i++){
        for(int j=0;j<3;j++){
            if(board[i][j] != 'X' && board[i][j] != 'O'){
                char temp = board[i][j];
                board[i][j] = 'O';
                int moveVal = minimax(false);
                board[i][j] = temp;

                if(moveVal > bestVal){
                    bestMove = {i,j};
                    bestVal = moveVal;
                }
            }
        }
    }
    return bestMove;
}

bool checkWin(char p) {
    for(int i=0;i<3;i++)
        if(board[i][0]==p && board[i][1]==p && board[i][2]==p) return true;
    for(int j=0;j<3;j++)
        if(board[0][j]==p && board[1][j]==p && board[2][j]==p) return true;
    if(board[0][0]==p && board[1][1]==p && board[2][2]==p) return true;
    if(board[0][2]==p && board[1][1]==p && board[2][0]==p) return true;
    return false;
}

void resetBoard() {
    char c='1';
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            board[i][j]=c++;
}

void playHuman() {
    resetBoard();
    int move;
    char turn='X';
    while(true){
        display();
        cout << "Player " << turn << " enter move: ";
        cin >> move;
        int r=(move-1)/3, c=(move-1)%3;
        if(board[r][c]=='X'||board[r][c]=='O') continue;
        board[r][c]=turn;

        if(checkWin(turn)){
            display();
            cout << "Player " << turn << " wins\n";
            break;
        }
        if(!isMovesLeft()){
            display();
            cout << "Draw\n";
            break;
        }
        turn = (turn=='X')?'O':'X';
    }
}

void playAI() {
    resetBoard();
    int move;
    while(true){
        display();
        cout << "Your move (X): ";
        cin >> move;
        int r=(move-1)/3, c=(move-1)%3;
        if(board[r][c]=='X'||board[r][c]=='O') continue;
        board[r][c]='X';

        if(checkWin('X')){
            display();
            cout << "You win\n";
            break;
        }
        if(!isMovesLeft()){
            display();
            cout << "Draw\n";
            break;
        }

        pair<int,int> best = findBestMove();
        board[best.first][best.second] = 'O';

        if(checkWin('O')){
            display();
            cout << "Computer wins\n";
            break;
        }
        if(!isMovesLeft()){
            display();
            cout << "Draw\n";
            break;
        }
    }
}

int main() {
    int choice;
    cout << "1. Human vs Human\n2. Human vs AI\n";
    cin >> choice;

    if(choice == 1) playHuman();
    else playAI();

    return 0;
}