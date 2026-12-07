
#include "Game.h"
#include <cstdlib>
#include <ctime>

int main()
{
    // Seed the random number generator once
    srand(static_cast<unsigned int>(time(0)));

    // Create and start the game
    Game myGame;
    myGame.run();

    return 0;
}
