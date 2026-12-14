#ifndef GAME_H
#define GAME_H
#include "board.h" //include board class
#include <deque> //provide the double ended queue data for undo
struct BoardState //new type that create  groups relsted info together
{
    //public members as default 
    //these all happenes before move
    bool revealed[9][9]; //store reveal status of  cells
    bool flagged[9][9];  //store flag status of cells
    char display[9][9];  //store visible character 
};
class Game
{
public:
    void run(); //accessible from main

private:
    Board board; //create board inside game

    // Stores previous board states for Undo
    std::deque<BoardState> history; //dequeue name = history ; inside<> decribe the info of dequeue

    // Maximum number of successful undos is three
    int undoCount = 0;

    void showMenu();  //prints instruction
    bool processCommand(); //reads and executes player commands
    void displayBoard();//prints the board and counters
    void revealDFS(int row, int col);//connects normal gameplay to the DFS traversal algorithm
};

#endif
