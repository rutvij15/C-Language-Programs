#include <iostream>
#include <vector>
#include <limits>

using namespace std;

class TicTacToe {
    vector<char> board;
    const char HUMAN = 'O';
    const char AI = 'X';
    const char EMPTY = ' ';

public:
    TicTacToe() : board(9, EMPTY) {}

    void printBoard() {
        for (int i = 0; i < 9; i++) {
            cout << (board[i] == EMPTY ? ' ' : board[i]);
            if (i % 3 != 2) cout << " | ";
            else if (i != 8) cout << "\n---------\n";
        }
        cout << "\n\n";
    }

    bool isMovesLeft() {
        for (char c : board) if (c == EMPTY) return true;
        return false;
    }

    char checkWinner() {
        int wins[8][3] = {
            {0,1,2},{3,4,5},{6,7,8},
            {0,3,6},{1,4,7},{2,5,8},
            {0,4,8},{2,4,6}
        };
        for (auto &w : wins) {
            if (board[w[0]] != EMPTY &&
                board[w[0]] == board[w[1]] &&
                board[w[1]] == board[w[2]]) {
                return board[w[0]];
            }
        }
        return EMPTY;
    }

    int minimax(bool isMax) {
        char win = checkWinner();
        if (win == AI) return 1;
        if (win == HUMAN) return -1;
        if (!isMovesLeft()) return 0;

        if (isMax) {
            int best = numeric_limits<int>::min();
            for (int i = 0; i < 9; i++) {
                if (board[i] == EMPTY) {
                    board[i] = AI;
                    best = max(best, minimax(false));
                    board[i] = EMPTY;
                }
            }
            return best;
        } else {
            int best = numeric_limits<int>::max();
            for (int i = 0; i < 9; i++) {
                if (board[i] == EMPTY) {
                    board[i] = HUMAN;
                    best = min(best, minimax(true));
                    board[i] = EMPTY;
                }
            }
            return best;
        }
    }

    int findBestMove() {
        int bestVal = numeric_limits<int>::min();
        int move = -1;
        for (int i = 0; i < 9; i++) {
            if (board[i] == EMPTY) {
                board[i] = AI;
                int score = minimax(false);
                board[i] = EMPTY;
                if (score > bestVal) {
                    bestVal = score;
                    move = i;
                }
            }
        }
        return move;
    }

    void play() {
        cout << "Tic-Tac-Toe (Human = O, AI = X)\n\n";
        printBoard();
        while (true) {
            int humanMove;
            cout << "Enter your move (0-8): ";
            cin >> humanMove;
            if (humanMove < 0 || humanMove > 8 || board[humanMove] != EMPTY) {
                cout << "Invalid move!\n";
                continue;
            }
            board[humanMove] = HUMAN;
            printBoard();
            if (checkWinner() == HUMAN) { cout << "Human wins!\n"; break; }
            if (!isMovesLeft()) { cout << "Draw!\n"; break; }

            cout << "AI is thinking...\n";
            int aiMove = findBestMove();
            board[aiMove] = AI;
            printBoard();
            if (checkWinner() == AI) { cout << "AI wins!\n"; break; }
            if (!isMovesLeft()) { cout << "Draw!\n"; break; }
        }
    }
};

int main() {
    TicTacToe game;
    game.play();
    return 0;
}
