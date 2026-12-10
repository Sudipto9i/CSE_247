
#include <iostream>
using namespace std;

int board[10][10];
int n;

/// Function 1: Check whether placing queen is safe
/// row = Current row
/// col = Current column
/// bool = Returns true or false
bool isSafe(int row, int col)
{
    /// Check same column (above)
    for (int i = 0; i < row; i++)
    {
        if (board[i][col] == 1)
            return false;
    }

    /// Check upper-left diagonal
    /// i-- = Move upward
    /// j-- = Move left
    for (int i = row - 1, j = col - 1;
         i >= 0 && j >= 0; i--, j--)
    {
        if (board[i][j] == 1)
            return false;
    }

    /// Check upper-right diagonal
    /// i-- = Move upward
    /// j++ = Move right
    for (int i = row - 1, j = col + 1;
         i >= 0 && j < n; i--, j++)
    {
        if (board[i][j] == 1)
            return false;
            /// If queen found, return false
    }
    /// If no attacking queen, then position is safe.
    return true;
}

/// Function 2: Solve N-Queen using Backtracking
bool solveNQueen(int row)
{
    /// Base case: All queens placed
    if (row == n)
        return true;

    /// Try every column
    /// Try placing a queen in every column of the current row
    for (int col = 0; col < n; col++)
    {
        /// Check Safety
        if (isSafe(row, col))
        {
            board[row][col] = 1;/// Here 1 means queen is placed.

            if (solveNQueen(row + 1))
                return true;

            /// Backtracking
            board[row][col] = 0;
            /// If the next row cannot be solved, remove the previously placed queen and try another column.
        }
    }

    return false;
}

/// Function 3: Print chessboard
void printBoard()
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
}

// Main Function
int main()
{
    cout << "Enter N: ";
    cin >> n;

    if (solveNQueen(0))
        printBoard();
    else
        cout << "No solution";

    return 0;
}
