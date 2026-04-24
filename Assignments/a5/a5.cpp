// a5.cpp
// Order and Chaos Game - CMPT 135 Assignment 5

/////////////////////////////////////////////////////////////////////////
//
// Student Info
// ------------
//
// Name : Abdalla Elboraei
// St.# : 301641695
// Email: ame16@sfu.ca
//
//
// Statement of Originality
// ------------------------
//
// All the code and comments below are my own original work. For any non-
// original work, I have provided citations in the comments with enough
// detail so that someone can see the exact source and extent of the
// borrowed work.
//
// In addition, I have not shared this work with anyone else, and I have
// not seen solutions from other students, tutors, websites, books,
// etc.
//
/////////////////////////////////////////////////////////////////////////

//
// You can use any other C++17 standard #includes that you need. Do not use any
// other libraries or substantial pieces of code from the web or other sources.
// We want to see your own work.
//

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cctype>

using namespace std;

// Player structure holds information about each player
// isHuman: true if human player, false if computer
// isOrder: true if player is Order, false if player is Chaos
struct Player
{
    bool isHuman;
    bool isOrder;
};

// GameBoard class handles all board operations
// Maintains the grid and provides game logic methods
class GameBoard
{
private:
    int size;                          // Size of the board (6-9)
    vector<vector<char>> board;        // 2D grid storing X, O, or .

public:
    // Constructor: initialize board with given size, all cells empty
    GameBoard(int n) : size(n), board(n, vector<char>(n, '.')) {}

    // Display the board with row/column labels
    // Rows labeled a-i, columns labeled 1-9
    void display()
    {
        // Print column numbers
        cout << "  ";
        for (int i = 0; i < size; i++)
            cout << i + 1 << " ";
        cout << endl;

        // Print each row with row letter and cell contents
        for (int i = 0; i < size; i++)
        {
            cout << char('a' + i) << " ";
            for (int j = 0; j < size; j++)
            {
                cout << board[i][j] << " ";
            }
            cout << endl;
        }
    }

    // Check if a move position is valid (within bounds and empty)
    bool isValidMove(int r, int c)
    {
        return r >= 0 && r < size && c >= 0 && c < size && board[r][c] == '.';
    }

    // Place a symbol (X or O) at the specified position
    void placeMove(int r, int c, char symbol)
    {
        board[r][c] = symbol;
    }

    // Check if the board is completely filled
    bool isFull()
    {
        for (auto &row : board)
        {
            for (char c : row)
            {
                if (c == '.')
                {
                    return false;
                }
            }
        }
        return true;
    }

    // Check if Order has achieved 5 in a row
    // Scans all cells in all 4 directions: horizontal, vertical, diagonal, anti-diagonal
    bool checkWin()
    {
        // Four directions to check: horizontal, vertical, diagonal, anti-diagonal
        int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};

        // For each cell on the board
        for (int r = 0; r < size; r++)
        {
            for (int c = 0; c < size; c++)
            {
                // Skip empty cells
                if (board[r][c] == '.')
                {
                    continue;
                }

                char start = board[r][c];

                // Check all 4 directions from this cell
                for (auto &d : directions)
                {
                    int count = 1;

                    // Look ahead up to 4 more cells in this direction
                    for (int k = 1; k < 5; k++)
                    {
                        int nr = r + d[0] * k;
                        int nc = c + d[1] * k;

                        // Stop if we go off the board
                        if (nr < 0 || nr >= size || nc < 0 || nc >= size)
                        {
                            break;
                        }

                        // Count matching symbols
                        if (board[nr][nc] == start)
                        {
                            count++;
                        }
                        else
                        {
                            break;
                        }
                    }

                    // If we found 5 or more in a row, Order wins
                    if (count >= 5)
                        return true;
                }
            }
        }
        return false;
    }

    // Find a move to block an opponent's 4-in-a-row
    // Looks for patterns: XXXX. or .XXXX and returns the empty position
    // Returns true if a blocking move is found
    bool findBlockingMove(int &outR, int &outC, char &outSymbol)
    {
        // Four directions to check
        int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};

        // Scan all cells on the board
        for (int r = 0; r < size; r++)
        {
            for (int c = 0; c < size; c++)
            {
                // Skip empty cells
                if (board[r][c] == '.')
                    continue;

                char symbol = board[r][c];

                // Check each direction
                for (auto &d : directions)
                {
                    int count = 1;
                    int emptyR = -1, emptyC = -1;

                    // Look ahead up to 4 cells
                    for (int k = 1; k < 5; k++)
                    {
                        int nr = r + d[0] * k;
                        int nc = c + d[1] * k;

                        if (nr < 0 || nr >= size || nc < 0 || nc >= size)
                            break;

                        if (board[nr][nc] == symbol)
                        {
                            count++;
                        }
                        else if (board[nr][nc] == '.' && emptyR == -1)
                        {
                            // Found an empty cell in the sequence
                            emptyR = nr;
                            emptyC = nc;
                        }
                        else
                        {
                            break;
                        }
                    }

                    // Case 1: Pattern XXXX. - block at the empty position
                    if (count == 4 && emptyR != -1)
                    {
                        outR = emptyR;
                        outC = emptyC;
                        outSymbol = symbol;
                        return true;
                    }

                    // Case 2: Pattern .XXXX - check if empty cell exists before the sequence
                    int prevR = r - d[0];
                    int prevC = c - d[1];

                    if (count == 4 &&
                        prevR >= 0 && prevR < size &&
                        prevC >= 0 && prevC < size &&
                        board[prevR][prevC] == '.')
                    {
                        outR = prevR;
                        outC = prevC;
                        outSymbol = symbol;
                        return true;
                    }
                }
            }
        }
        return false;
    }

    // Getter function to return board size
    int getSize() { return size; }
};

// Handle human player's move input and validation
void humanMove(GameBoard &board)
{
    string input;
    int r, c;
    char symbol;

    // Loop until valid move is entered
    while (true)
    {
        cout << "Enter move (e.g. a3X): ";
        cin >> input;

        // Allow player to quit
        if (input == "q" || input == "Q")
        {
            cout << "You resigned. Computer wins!\n";
            exit(0);
        }

        // Input must be exactly 3 characters (e.g., "a3X")
        if (input.size() != 3)
        {
            continue;
        }

        // Parse input: row letter (a-i), column number (1-9), symbol (X or O)
        r = input[0] - 'a';
        c = input[1] - '1';
        symbol = toupper(input[2]);

        // Validate symbol and move position
        if ((symbol != 'X' && symbol != 'O') || !board.isValidMove(r, c))
        {
            cout << "Invalid move. Try again.\n";
        }
        else
        {
            // Place the move and exit the loop
            board.placeMove(r, c, symbol);
            break;
        }
    }
}

// Handle computer's move - tries to block, otherwise plays randomly
void computerMove(GameBoard &board)
{
    int r, c;
    char symbol;

    // First priority: try to block Order's winning move
    if (board.findBlockingMove(r, c, symbol))
    {
        board.placeMove(r, c, symbol);
        cout << "Computer blocks: " << char('a' + r) << c + 1 << symbol << endl;
        return;
    }

    // Second priority: random valid move
    int size = board.getSize();
    while (true)
    {
        r = rand() % size;
        c = rand() % size;
        // Computer randomly chooses X or O
        symbol = (rand() % 2 == 0) ? 'X' : 'O';

        if (board.isValidMove(r, c))
        {
            board.placeMove(r, c, symbol);
            cout << "Computer plays: " << char('a' + r) << c + 1 << symbol << endl;
            break;
        }
    }
}

// Main game loop - handles game setup, turns, and win conditions
void playGame()
{
    int size;

    // Display game instructions
    cout << "Welcome to Order and Chaos!\n";
    cout << "Enter moves in the format: a3X\n";
    cout << "Row (a-i), Column (1-9), Symbol (X or O)\n";
    cout << "Order wins by making 5 in a row.\n";
    cout << "Chaos wins by preventing this.\n\n";

    // Get board size from user (must be 6-9)
    cout << "Enter board size (6-9): ";
    while (true)
    {
        cin >> size;
        if (size >= 6 && size <= 9)
        {
            break;
        }
        cout << "Invalid size. Enter a number between 6 and 9: ";
    }

    // Create the game board
    GameBoard board(size);

    // Set up players
    Player human;
    Player computer;
    human.isHuman = true;
    computer.isHuman = false;

    // Randomly assign Order/Chaos roles and who goes first
    srand(time(0));
    human.isOrder = rand() % 2;
    computer.isOrder = !human.isOrder;
    bool humanTurn = rand() % 2;

    // Announce roles
    cout << (human.isOrder ? "You are Order\n" : "You are Chaos\n");
    cout << (computer.isOrder ? "Computer is Order\n" : "Computer is Chaos\n");

    // Main game loop
    while (true)
    {
        // Display current board state
        board.display();

        // Execute move based on whose turn it is
        if (humanTurn)
        {
            humanMove(board);
        }
        else
        {
            computerMove(board);
        }

        // Check if Order has won (5 in a row)
        if (board.checkWin())
        {
            board.display();

            // Since checkWin() checks for 5-in-a-row of any symbol,
            // this means Order has won. Determine winner by who is Order.
            if (human.isOrder)
                cout << "Order wins! Human wins!\n";
            else
                cout << "Order wins! Computer wins!\n";

            break;
        }

        // Check if board is full (draw - Chaos wins)
        if (board.isFull())
        {
            board.display();
            cout << "Board full. Chaos wins!\n";
            break;
        }

        // Switch turns
        humanTurn = !humanTurn;
    }
}

// Main function - handles multiple games
int main()
{
    char again;
    do
    {
        playGame();
        cout << "Play again? (y/n): ";
        cin >> again;
    } while (again == 'y' || again == 'Y');
    return 0;
} // main