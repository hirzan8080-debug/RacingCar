#pragma once

// ============================================================
//  Game.h
//  Kelas utama yang mengelola window dan state machine
// ============================================================

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <map>
#include <memory>
#include <string>
#include "State.h"
#include "constants.h"

class Game
{
public:
    Game(std::string const & title, unsigned width, unsigned height);

    // Loop utama game
    void start();

private:
    sf::RenderWindow window;

    // Peta semua state: int ID -> pointer unik ke State
    std::map<int, std::unique_ptr<State>> states;

    int  current_state;
    bool running;

    void handle_events();
    void delay(sf::Clock & clock) const;
};
