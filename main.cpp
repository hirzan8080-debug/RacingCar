// ============================================================
//  main.cpp
//  Entry point game Racing Car
// ============================================================

#include "Game.h"
#include "constants.h"
#include <cstdlib>
#include <ctime>

int main()
{
    // Seed random untuk penempatan obstacle acak
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    Game game { "Racing Car", WINDOW_WIDTH, WINDOW_HEIGHT };
    game.start();

    return 0;
}
