#include "Game.h"//include game header
#include <cstdlib>//provides srand()
#include <ctime>//provides time

int main()
{
    // Seed the random number generator once
    srand(static_cast<unsigned int>(time(0)));//s rand->Seeds the pseudorandom number generator

    // Create and start the game
    Game myGame;
    myGame.run();  //start the actual game

    return 0;
}
