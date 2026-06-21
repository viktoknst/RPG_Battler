#include "include/Game.h"
#include <ctime>
#include <cstdlib>

int main()
{
    srand((unsigned)time(0));

    Game game;
    game.run();

    return 0;
}
