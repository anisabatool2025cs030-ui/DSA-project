#include "Board.h"
#include <cstdlib>
#include <ctime>

// Constructor
Board::Board()
{
    initializeBoard();
    placeMines();
    calculateAdjacentMines();
}

// Initialize all 81 cells
void Board::initializeBoard()
{
    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            internalBoard[row][col] = Cell();
            displayBoard[row][col] = '#';
        }
    }
}

// Place exactly 10 random mines
void Board::placeMines()
{
    srand(time(0));

    int minesPlaced = 0;

    while (minesPlaced < 10)
    {
        int row = rand() % SIZE;
        int col = rand() % SIZE;

        // Check if this cell already has a mine
        if (!internalBoard[row][col].getHasMine())
        {
            internalBoard[row][col].setHasMine(true);
            minesPlaced++;
        }
    }
}

// Calculate mines around every cell
void Board::calculateAdjacentMines()
{
    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            // If this cell contains a mine, skip it
            if (internalBoard[row][col].getHasMine())
            {
                continue;
            }

            int count = 0;

            // Check all 8 neighboring cells
            for (int i = -1; i <= 1; i++)
            {
                for (int j = -1; j <= 1; j++)
                {
                    int newRow = row + i;
                    int newCol = col + j;

                    // Check board boundaries
                    if (newRow >= 0 && newRow < SIZE &&
                        newCol >= 0 && newCol < SIZE)
                    {
                        if (internalBoard[newRow][newCol].getHasMine())
                        {
                            count++;
                        }
                    }
                }
            }

            // Store the neighboring mine count
            internalBoard[row][col].setAdjacentMines(count);
        }
    }
}
// Get information about a particular cell
Cell& Board::getCell(int row, int col)
{
    return internalBoard[row][col];
}

// Get what the player sees
char Board::getDisplayCell(int row, int col)
{
    return displayBoard[row][col];
}

// Change what the player sees
void Board::setDisplayCell(int row, int col, char value)
{
    displayBoard[row][col] = value;
}


