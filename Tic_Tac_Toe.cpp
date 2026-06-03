#include <iostream>
#include <vector>

using namespace std;

// Function to print the current state of the 3x3 board
void drawBoard(const vector<char>& board) {
    cout << "\n";
    cout << " " << board[0] << " | " << board[1] << " | " << board[2] << " \n";
    cout << "---|---|---\n";
    cout << " " << board[3] << " | " << board[4] << " | " << board[5] << " \n";
    cout << "---|---|---\n";
    cout << " " << board[6] << " | " << board[7] << " | " << board[8] << " \n";
    cout << "\n";
}

// Function to check if a player has won the game
bool checkWin(const vector<char>& board, char player) {
    // Winning combinations (Rows, Columns, and Diagonals)
    const int winPatterns[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // Rows
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // Columns
        {0, 4, 8}, {2, 4, 6}             // Diagonals
    };

    for (int i = 0; i < 8; i++) {
        if (board[winPatterns[i][0]] == player &&
            board[winPatterns[i][1]] == player &&
            board[winPatterns[i][2]] == player) {
            return true;
        }
    }
    return false;
}

// Function to check if the board is completely full (Draw match)
bool checkDraw(const vector<char>& board) {
    for (int i = 0; i < 9; i++) {
        if (board[i] != 'X' && board[i] != 'O') {
            return false; // Found an empty spot, not a draw
        }
    }
    return true;
}

int main() {
    cout << "=================================\n";
    cout << "     CodeAlpha Tic-Tac-Toe Game  \n";
    cout << "=================================\n";

    char playAgain;
    do {
        // Initialize the board with numbers 1 to 9 as guides for players
        vector<char> board = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
        char currentPlayer = 'X';
        bool gameFinished = false;

        while (!gameFinished) {
            drawBoard(board);
            int choice;
            cout << "Player " << currentPlayer << ", enter a position (1-9): ";
            
            // Validate if the input is an integer
            if (!(cin >> choice)) {
                cout << "Invalid input! Please enter a number between 1 and 9.\n";
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }

            // Validate position range and check if the cell is already occupied
            if (choice < 1 || choice > 9 || board[choice - 1] == 'X' || board[choice - 1] == 'O') {
                cout << "Invalid move or position already taken! Try again.\n";
                continue;
            }

            // Update the board with the player's mark
            board[choice - 1] = currentPlayer;

            // Check for a win
            if (checkWin(board, currentPlayer)) {
                drawBoard(board);
                cout << "🎉 Congratulations! Player " << currentPlayer << " wins! 🎉\n";
                gameFinished = true;
            }
            // Check for a draw
            else if (checkDraw(board)) {
                drawBoard(board);
                cout << "🤝 It's a Draw match! Well played both. 🤝\n";
                gameFinished = true;
            }
            // Switch player turns
            else {
                currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
            }
        }

        cout << "Do you want to play again? (y/n): ";
        cin >> playAgain;

    } while (playAgain == 'y' || playAgain == 'Y');

    cout << "\nThank you for playing CodeAlpha Tic-Tac-Toe! Exiting...\n";
    return 0;
}