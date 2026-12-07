
#ifndef GAME_H
#define GAME_H

#include "board.h"
#include <deque>

struct BoardState
{
    bool revealed[9][9];
    bool flagged[9][9];
    char display[9][9];
};

class Game
{
public:
    void run();

private:
    Board board;

    // Stores previous board states for Undo
    std::deque<BoardState> history;

    // Maximum number of successful undos is three
    int undoCount = 0;

    void showMenu();
    bool processCommand();
    void displayBoard();
    void revealDFS(int row, int col);
};

#endif
