#ifndef GAME_H //prevent the same header file for being incclude in multiple lines
#define GAME_H
#include "board.h"
class Game
{
public:
    void run();   // this will start game

private:
    Board board;
    void showMenu(); // used to display the game menu
    bool processCommand();//read and process the player command/
    void displayBoard();
};

#endif // completes the header guard

