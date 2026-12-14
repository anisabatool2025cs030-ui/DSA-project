#include "Cell.h"   //include header file
// Constructor: gives every new cell its default values
Cell::Cell() //scope resolution operator
{
    hasMine = false;     //initlaize the empty cells 
    isRevealed = false;
    isFlagged = false;
    adjacentMines = 0;
}

// Getters: return the information stored in a cell

bool Cell::getHasMine()
{
    return hasMine;
}

bool Cell::getIsRevealed()
{
    return isRevealed;
}

bool Cell::getIsFlagged()
{
    return isFlagged;
}

int Cell::getAdjacentMines()
{
    return adjacentMines;
}

// Setters: change the information stored in a cell

void Cell::setHasMine(bool mine)
{
    hasMine = mine;
}

void Cell::setIsRevealed(bool revealed)
{
    isRevealed = revealed;
}

void Cell::setIsFlagged(bool flagged)
{
    isFlagged = flagged;
}

void Cell::setAdjacentMines(int count)
{
    adjacentMines = count;
}
