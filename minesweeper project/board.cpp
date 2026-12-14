#include "board.h"  //include the header file
#include <cstdlib>  //random number functions such as rand()

// Constructor
Board::Board()
{
    initializeBoard(); //here order matter
    placeMines();     //initalize-> placemine -> adjust neighbours
    calculateAdjacentMines();
}

// Initialize all 81 cells
void Board::initializeBoard()
{
    for (int row = 0; row < SIZE; row++)  //initialize row
    {
        for (int col = 0; col < SIZE; col++)  //initialize columns
        {
            internalBoard[row][col] = Cell(); //new objects for cell
            displayBoard[row][col] = '#';  //hides the cell
        }
    }
}

// Place exactly 10 random mines
void Board::placeMines()
{
    int minesPlaced = 0;   //shows many unique mines are placed

    while (minesPlaced < 10) //check mine 
    {
        int row = rand() % SIZE;  //generate random coordinate in row
        int col = rand() % SIZE;  //generate random coordinate in column

        // Prevent duplicate mines
        if (!internalBoard[row][col].getHasMine())//check does a cell contain mine
        {
            internalBoard[row][col].setHasMine(true);//place mines
            internalBoard[row][col].setAdjacentMines(-1);//set surounding of the mines

            minesPlaced++; // increment th ecount of mine
        }
    }
}

// Calculate neighboring mines
void Board::calculateAdjacentMines()
{
    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
          
            if (internalBoard[row][col].getHasMine())//check if the current cell is mine
            {
                continue;
            }

            int count = 0;

            // Check all 8 neighboring cells
            for (int i = -1; i <= 1; i++)
            {
                for (int j = -1; j <= 1; j++)
                {
                    // Skip the  cell with  mine 
                    if (i == 0 && j == 0) // i = row , j= col
                        continue;

                    int newRow = row + i;
                    int newCol = col + j;

                    // Check board boundaries
                    if (newRow >= 0 && newRow < SIZE &&
                        newCol >= 0 && newCol < SIZE)//the neighbours should not execed the surroundings
                    {
                        if (internalBoard[newRow][newCol].getHasMine())//check neighbour cell
                        {
                            count++;//if mine found add to the count
                        }
                    }
                }
            }

            internalBoard[row][col].setAdjacentMines(count);//After checking all valid neighbors, save the result inside the original cell.
        }
    }
}

// Get information about a particular cell 
Cell& Board::getCell(int row, int col)//& reference the changes occur to the same board otherwise it make copy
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
