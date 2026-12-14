#pragma once
class Cell
{
private:
    bool hasMine;      //has mine or not 
    bool isRevealed;   //check reveal cell that is open or not
    bool isFlagged;    //player marked flag or not
    int adjacentMines; //num of mines 

public:
    Cell();
    // get the values
    bool getHasMine(); 
    bool getIsRevealed(); 
    bool getIsFlagged();
    int getAdjacentMines(); //0 to 8 neighbours of -1 (mine)
    //set the values
    void setHasMine(bool mine);
    void setIsRevealed(bool revealed);
    void setIsFlagged(bool flagged);
    void setAdjacentMines(int count);
};

