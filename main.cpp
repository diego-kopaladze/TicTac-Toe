#include <iostream>
#include <array>
#include <algorithm>

using namespace std;

const int winningPositions[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
    {0, 4, 8}, {2, 4, 6}
};

void printBoard(const array<char, 9>& board) {
    cout << "\n";
    for (int i = 0; i < 9; i++) {
        if (board[i] == ' ')
            cout << " " << i + 1 << " ";
        else
            cout << " " << board[i] << " ";

        if (i % 3 != 2) cout << "|";
        if (i % 3 == 2 && i != 8) cout << "\n---+---+---\n";
    }
    cout << "\n";
}

char checkWinner(const array<char, 9>& board) {
    for (auto& line : winningPositions) {
        char a = board[line[0]];
        char b = board[line[1]];
        char c = board[line[2]];
        if (a == b && b == c && a != ' ')
            return a;
    }
    return ' ';
}

int main() {
    array<char, 9> board;
    board.fill(' '); // start empty
    char currentPlayer = 'X';
    int move;
    int movesMade = 0;

    while (true) {
        printBoard(board);
        cout << "Player " << currentPlayer << ", enter position (1-9): ";
        cin >> move;

        if (cin.fail() || move < 1 || move > 9 || board[move - 1] != ' ') {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid move. Try again.\n";
            continue;
        }

        board[move - 1] = currentPlayer;
        movesMade++;

        char winner = checkWinner(board);
        if (winner != ' ') {
            printBoard(board);
            cout << "Player " << winner << " wins!\n";
            break;
        }

        if (movesMade == 9) {
            printBoard(board);
            cout << "It's a draw!\n";
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
    return 0;
}
