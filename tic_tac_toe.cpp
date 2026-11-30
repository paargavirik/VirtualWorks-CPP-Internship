#include <iostream>
using namespace std;

char board[3][3] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'}
};

void displayBoard() {
    cout << "\n";
    for (int i = 0; i < 3; i++) {
        cout << " " << board[i][0] << " | " << board[i][1] << " | " << board[i][2] << endl;
        if (i < 2) cout << "---|---|---" << endl;
    }
    cout << "\n";
}

bool checkWin(char mark) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == mark && board[i][1] == mark && board[i][2] == mark) return true;
        if (board[0][i] == mark && board[1][i] == mark && board[2][i] == mark) return true;
    }
    if (board[0][0] == mark && board[1][1] == mark && board[2][2] == mark) return true;
    if (board[0][2] == mark && board[1][1] == mark && board[2][0] == mark) return true;
    return false;
}

int main() {
    int player = 1, choice;
    char mark;
    int moves = 0;

    cout << "===== TIC-TAC-TOE GAME =====" << endl;
    cout << "Player 1 (X)  -  Player 2 (O)" << endl;

    while (moves < 9) {
        displayBoard();
        player = (moves % 2 == 0) ? 1 : 2;
        mark = (player == 1) ? 'X' : 'O';

        cout << "Player " << player << " (" << mark << "), enter a position (1-9): ";
        cin >> choice;

        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;

        if (choice >= 1 && choice <= 9 && board[row][col] != 'X' && board[row][col] != 'O') {
            board[row][col] = mark;
            moves++;

            if (checkWin(mark)) {
                displayBoard();
                cout << "Congratulations! Player " << player << " (" << mark << ") wins!" << endl;
                return 0;
            }
        } else {
            cout << "Invalid move! Position already taken or out of range. Try again." << endl;
        }
    }

    displayBoard();
    cout << "It's a Draw!" << endl;
    return 0;
}
