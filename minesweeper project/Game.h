#ifndef GAME_H //prevent the same header file for being incclude in multiple lines
#define GAME_H
class Game
{
public:
    void run();   // this will start game

private:
    void showMenu(); // used to display the game menu
    
    void processCommand();//read and process the player command/
};

#endif // completes the header guard

