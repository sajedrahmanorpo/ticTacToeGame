/*
    Tic-Tac-Toe (Human vs Unbeatable Computer)
    -------------------------------------------
    Compile : g++ -std=c++17 -Wall -Wextra -o ticTacToeGame ProjectsByUsingCPP/ticTacToeGame.cpp
    Run     : ./ticTacToeGame

    You play 'X', the computer plays 'O' and uses the Minimax
    algorithm, so it never loses (best you can do is a draw).
*/

#include <algorithm>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
using namespace std;

const char HUMAN = 'X';
const char COMPUTER = 'O';
const char EMPTY = ' ';

vector<char> board(9, EMPTY);

void printBoard() {
    cout << "\n";
    for (int r = 0; r < 3; r++) {
        cout << "  ";
        for (int c = 0; c < 3; c++) {
            int i = r * 3 + c;
            char ch = board[i];
            if (ch == EMPTY) cout << (i + 1); // show cell number if empty
            else cout << ch;
            if (c < 2) cout << " | ";
        }
        cout << "\n";
        if (r < 2) cout << " ---+---+---\n";
    }
    cout << "\n";
}

// Returns HUMAN, COMPUTER, 'D' (draw) or 0 (game not over)
char checkWinner() {
    const int lines[8][3] = {
        {0,1,2},{3,4,5},{6,7,8}, // rows
        {0,3,6},{1,4,7},{2,5,8}, // cols
        {0,4,8},{2,4,6}          // diagonals
    };
    for (auto &l : lines) {
        if (board[l[0]] != EMPTY && board[l[0]] == board[l[1]] && board[l[1]] == board[l[2]])
            return board[l[0]];
    }
    for (char c : board) if (c == EMPTY) return 0; // not full -> not over
    return 'D'; // full board, no winner
}

int minimax(int depth, bool isMaximizing) {
    char result = checkWinner();
    if (result == COMPUTER) return 10 - depth;
    if (result == HUMAN) return depth - 10;
    if (result == 'D') return 0;

    if (isMaximizing) {
        int best = numeric_limits<int>::min();
        for (int i = 0; i < 9; i++) {
            if (board[i] == EMPTY) {
                board[i] = COMPUTER;
                best = max(best, minimax(depth + 1, false));
                board[i] = EMPTY;
            }
        }
        return best;
    } else {
        int best = numeric_limits<int>::max();
        for (int i = 0; i < 9; i++) {
            if (board[i] == EMPTY) {
                board[i] = HUMAN;
                best = min(best, minimax(depth + 1, true));
                board[i] = EMPTY;
            }
        }
        return best;
    }
}

// Returns the best cell index (0-8) for the computer,
// or -1 if there is no empty cell.
int bestMove() {
    int bestVal = numeric_limits<int>::min();
    int move = -1;
    for (int i = 0; i < 9; i++) {
        if (board[i] == EMPTY) {
            board[i] = COMPUTER;
            int moveVal = minimax(0, false);
            board[i] = EMPTY;
            if (moveVal > bestVal) {
                bestVal = moveVal;
                move = i;
            }
        }
    }
    return move;
}

void announceResult(char result) {
    if (result == HUMAN) cout << "You win! Impressive -- the AI slipped up.\n";
    else if (result == COMPUTER) cout << "Computer wins! Better luck next time.\n";
    else cout << "It's a draw!\n";
}

// Ask a yes/no question until the player answers y or n.
// Returns false if input ends (EOF) before a valid answer.
bool askYesNo(const char *question, bool &answer) {
    while (true) {
        cout << question;
        string reply;
        if (!(cin >> reply)) return false; // no more input (e.g. EOF)
        if (reply == "y" || reply == "Y" || reply == "yes" || reply == "Yes") {
            answer = true;
            return true;
        }
        if (reply == "n" || reply == "N" || reply == "no" || reply == "No") {
            answer = false;
            return true;
        }
        cout << "Please answer y or n.\n";
    }
}

int main() {
    cout << "===== TIC-TAC-TOE : You (X) vs Computer (O) =====\n";
    cout << "Enter a number 1-9 to place your mark:\n";
    cout << " 1 | 2 | 3 \n ---+---+---\n 4 | 5 | 6 \n ---+---+---\n 7 | 8 | 9 \n";

    bool playAgain = true;
    while (playAgain) {
        fill(board.begin(), board.end(), EMPTY);

        // Ask who goes first
        bool humanTurn = true;
        if (!askYesNo("\nDo you want to go first? (y/n): ", humanTurn)) break;

        while (true) {
            printBoard();
            char result = checkWinner();
            if (result != 0) {
                announceResult(result);
                break;
            }

            if (humanTurn) {
                int choice;
                cout << "Your move (1-9): ";
                if (!(cin >> choice)) {
                    if (cin.eof()) { cout << "\nNo more input, exiting.\n"; return 0; }
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Please enter a number.\n";
                    continue;
                }
                choice--;
                if (choice < 0 || choice > 8 || board[choice] != EMPTY) {
                    cout << "Invalid move, try again.\n";
                    continue;
                }
                board[choice] = HUMAN;
            } else {
                cout << "Computer is thinking...\n";
                int move = bestMove();
                if (move == -1) break; // no empty cell; should not happen
                board[move] = COMPUTER;
            }
            humanTurn = !humanTurn;
        }

        if (!askYesNo("Play again? (y/n): ", playAgain)) break;
    }

    cout << "Thanks for playing!\n";
    return 0;
}
