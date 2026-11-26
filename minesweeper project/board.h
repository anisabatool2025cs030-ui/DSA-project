
#pragma once

#include "Cell.h"  //allows board to use our cell class

class Board
{
private:

    // Board dimensions
    static const int SIZE = 9; //defines a 9x9 board

    // Internal board stores actual cell information
    Cell internalBoard[SIZE][SIZE]; //stores 81 cell objects

    // Display board stores what the player sees
    char displayBoard[SIZE][SIZE]; //stores the player's visible voard

public:

    // Constructor
    Board();

    // Initialize the board
    void initializeBoard();

    // Place 10 random mines
    void placeMines();  //will place exactly 10 mines

    // Count neighboring mines
    void calculateAdjacentMines(); //will count surroundings mines

    // Access cell information
    Cell& getCell(int row, int col);

    // Access display board
    char getDisplayCell(int row, int col);
    void setDisplayCell(int row, int col, char value);
};

