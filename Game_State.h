#pragma once

// ============================================================
//  Game_State.h
//  Inti gameplay: countdown, balapan, obstacle, finish
// ============================================================

#include <SFML/Graphics.hpp>
#include <array>
#include <vector>
#include <string>
#include "State.h"
#include "constants.h"

// ---- Sub-state dalam gameplay ----
enum class PlayPhase { COUNTDOWN, RACING, FINISHED, GAME_OVER };

// ---- Data satu obstacle ----
struct Obstacle
{
    sf::RectangleShape body;
    sf::RectangleShape top_bar;   // "atap" agar mirip mobil lawan
    bool active { false };
};

class Game_State : public State
{
public:
    Game_State();

    void update()                           override;
    void render(sf::RenderWindow & window)  override;
    void handle_event(sf::Event const & e)  override;
    int  get_next_state()                   override;

private:
    sf::Font font;

    // ---- Latar / jalan ----
    sf::RectangleShape background;
    sf::RectangleShape road;
    std::array<sf::RectangleShape, 8> road_stripes;
    float stripe_offset { 0.0f };
    float stripe_speed  { OBS_SPEED };  // ikuti kecepatan obstacle

    // ---- Mobil pemain ----
    sf::RectangleShape car_body;
    sf::RectangleShape car_roof;
    sf::RectangleShape car_wheel_fl, car_wheel_fr;
    sf::RectangleShape car_wheel_bl, car_wheel_br;
    float car_x, car_y;

    // Input state
    bool key_w { false }, key_a { false }, key_d { false };

    // ---- Obstacle ----
    std::array<Obstacle, MAX_OBSTACLES> obstacles;
    sf::Clock spawn_clock;
    float     spawn_interval { 1.8f };  // detik antar spawn

    // ---- Garis finish ----
    sf::RectangleShape finish_line;
    sf::Text finish_label;

    // ---- Progress bar jarak ke finish ----
    float   travel_distance  { 0.0f };    // total pixel yang sudah ditempuh
    float   finish_distance  { 3500.0f }; // jarak total menuju finish
    sf::RectangleShape progress_bg;
    sf::RectangleShape progress_fill;
    sf::Text           progress_label;

    // ---- Countdown ----
    PlayPhase phase { PlayPhase::COUNTDOWN };
    int       countdown_num { 5 };
    sf::Clock countdown_clock;
    sf::Text  countdown_text;
    bool      finish_visible { false };   // garis finish muncul saat hampir selesai

    // ---- Skor & waktu ----
    sf::Clock race_clock;
    float     elapsed_race  { 0.0f };
    int       score         { 0 };
    sf::Text  score_text;
    sf::Text  hud_speed_text;

    // ---- Overlay pesan ----
    sf::Text overlay_text;
    sf::Text overlay_sub;
    sf::RectangleShape overlay_bg;

    // ---- Efek kilat saat game over ----
    float flash_timer { 0.0f };
    bool  show_flash  { false };

    // Delay sebelum pindah state
    sf::Clock result_clock;
    bool result_shown { false };

    void reset_game();
    void init_obstacles();
    void spawn_obstacle();
    void update_countdown();
    void update_racing();
    void check_collision();
    void check_finish();
    void draw_car(sf::RenderWindow & w);
    void draw_hud(sf::RenderWindow & w);
    void update_stripes(float dt);
    void place_obstacle_randomly(Obstacle & obs);
    sf::Color random_car_color();
};
