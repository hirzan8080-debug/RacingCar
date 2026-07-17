#pragma once

// ============================================================
//  State.h
//  Kelas abstrak dasar untuk setiap state dalam game
// ============================================================

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "constants.h"

class State
{
public:
    virtual ~State() = default;

    // Dipanggil setiap frame untuk logika game
    virtual void update() = 0;

    // Dipanggil setiap frame untuk menggambar ke window
    virtual void render(sf::RenderWindow & window) = 0;

    // Dipanggil setiap kali ada event (keyboard, mouse, dll.)
    virtual void handle_event(sf::Event const & event) = 0;

    // Mengembalikan state berikutnya (default: tetap di state ini)
    virtual int get_next_state() { return next_state; }

protected:
    int next_state { -999 };   // nilai sentinel "belum berubah"
};
