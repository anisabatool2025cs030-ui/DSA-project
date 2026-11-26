#pragma once
class Cell
{
private:
    bool hasMine;
    bool isRevealed;
    bool isFlagged;
    int adjacentMines;

public:
    Cell();

    bool getHasMine();
    bool getIsRevealed();
    bool getIsFlagged();
    int getAdjacentMines();

    void setHasMine(bool mine);
    void setIsRevealed(bool revealed);
    void setIsFlagged(bool flagged);
    void setAdjacentMines(int count);
};

