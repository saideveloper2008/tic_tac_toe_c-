// Tic-Tac-Toe Game in C++
// A console-based game for two players: X and O.
// Players take turns choosing a position (1-9) on a 3x3 board.

#include <iostream>
#include <limits>
#include <cstdlib>

using namespace std;

const int SIZE = 3;

// Resets the board so each cell shows its position number (1-9)
void resetBoard(char board[SIZE][SIZE]) {
    char cell = '1';
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = cell++;
        }
    }
}

// Displays the current state of the board
void displayBoard(const char board[SIZE][SIZE]) {
    cout << "\n";
    for (int i = 0; i < SIZE; i++) {
        cout << "     ";
        for (int j = 0; j < SIZE; j++) {
            cout << " " << board[i][j] << " ";
            if (j < SIZE - 1) cout << "|";
        }
        cout << "\n";
        if (i < SIZE - 1) cout << "     ---+---+---\n";
    }
    cout << "\n";
}

// Reads a valid integer from the user (handles non-numeric input)
int readInt(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            return value;
        }
        if (cin.eof()) {                                     // input stream closed
            cout << "\nNo more input. Exiting.\n";
            exit(0);
        }
        cout << "Invalid input! Please enter a number between 1 and 9.\n";
        cin.clear();                                         // reset error state
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard bad input
    }
}

// Prompts the player for a move and updates the board if it is valid
void makeMove(char board[SIZE][SIZE], char player) {
    while (true) {
        int move = readInt(string("Player ") + player + ", enter your move (1-9): ");

        if (move < 1 || move > 9) {
            cout << "Out of range! Choose a number from 1 to 9.\n";
            continue;
        }

        int row = (move - 1) / SIZE;
        int col = (move - 1) % SIZE;

        if (board[row][col] == 'X' || board[row][col] == 'O') {
            cout << "That cell is already taken! Try another one.\n";
            continue;
        }

        board[row][col] = player;   // update the board
        return;
    }
}

// Checks whether the given player has three in a row
bool checkWin(const char board[SIZE][SIZE], char player) {
    // Rows and columns
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
            return true;
        if (board[0][i] == player && board[1][i] == player && board[2][i] == player)
            return true;
    }
    // Diagonals
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
        return true;
    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
        return true;

    return false;
}

// Checks whether every cell is filled (draw if nobody has won)
bool checkDraw(const char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return false;
        }
    }
    return true;
}

void playGame() {
    char board[SIZE][SIZE];
    char currentPlayer = 'X';
    bool gameOver = false;

    resetBoard(board);

    while (!gameOver) {
        displayBoard(board);
        cout << "Game status: ONGOING\n";

        makeMove(board, currentPlayer);

        if (checkWin(board, currentPlayer)) {
            displayBoard(board);
            cout << "Game status: FINISHED\n";
            cout << "Congratulations! Player " << currentPlayer << " wins!\n";
            gameOver = true;
        } else if (checkDraw(board)) {
            displayBoard(board);
            cout << "Game status: FINISHED\n";
            cout << "It's a draw!\n";
            gameOver = true;
        } else {
            // Switch players
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }
}

int main() {
    char again;

    cout << "=====================================\n";
    cout << "      WELCOME TO TIC-TAC-TOE         \n";
    cout << "=====================================\n";
    cout << "Player 1 = X    |    Player 2 = O\n";
    cout << "Enter the number of the cell you want to mark.\n";

    do {
        playGame();

        cout << "\nDo you want to play again? (y/n): ";
        cin >> again;
    } while (again == 'y' || again == 'Y');

    cout << "\nThanks for playing. Goodbye!\n";
    return 0;
}
