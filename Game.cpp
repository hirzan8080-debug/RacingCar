// ============================================================
//  Game.cpp
//  Kelas utama: mengelola window, state machine, dan loop utama
// ============================================================

#include "Game.h"
#include "Menu_State.h"
#include "Game_State.h"
#include "Option_State.h"
#include "constants.h"

using namespace sf;

Game::Game(std::string const & title, unsigned width, unsigned height)
    : window { VideoMode { width, height },
               title,
               Style::Titlebar | Style::Close },
      current_state { MENU_STATE },
      running { true }
{
    // Daftarkan semua state ke dalam map
    states.insert({ MENU_STATE,
                    std::make_unique<Menu_State>() });

    states.insert({ GAME_STATE,
                    std::make_unique<Game_State>() });

    states.insert({ OPTION_STATE,
                    std::make_unique<Option_State>() });
}

void Game::start()
{
    Clock clock {};
    while (running)
    {
        // 1. Tangani event (keyboard, mouse, close window)
        handle_events();

        // Cek apakah state berikutnya adalah EXIT
        if (current_state == EXIT_STATE)
        {
            running = false;
            break;
        }

        // 2. Update logika state saat ini
        states.at(current_state)->update();

        // 3. Bersihkan window
        window.clear();

        // 4. Render state saat ini
        states.at(current_state)->render(window);

        // 5. Tampilkan frame
        window.display();

        // 6. Ambil state berikutnya
        int next = states.at(current_state)->get_next_state();
        if (next != current_state && states.count(next))
            current_state = next;
        else if (next == EXIT_STATE)
            running = false;

        // 7. Kontrol framerate
        delay(clock);
    }
    window.close();
}

void Game::handle_events()
{
    Event event;
    while (window.pollEvent(event))
    {
        if (event.type == Event::Closed)
            running = false;

        if (states.count(current_state))
            states.at(current_state)->handle_event(event);
    }
}

void Game::delay(sf::Clock & clock) const
{
    sf::sleep(milliseconds((int)(1000.0f / fps)) - clock.getElapsedTime());
    clock.restart();
}
