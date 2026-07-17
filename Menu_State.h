#pragma once

// ============================================================
//  Menu_State.h
//  Halaman utama: START, OPTION, EXIT
// ============================================================

#include <SFML/Graphics.hpp>
#include <array>
#include "State.h"

class Menu_State : public State
{
public:
    Menu_State();

    void update()                           override;
    void render(sf::RenderWindow & window)  override;
    void handle_event(sf::Event const & e)  override;
    int  get_next_state()                   override;

private:
    sf::Font font;

    // Latar belakang
    sf::RectangleShape background;
    sf::RectangleShape road;

    // Dekorasi mobil
    sf::RectangleShape deco_car_body;
    sf::RectangleShape deco_car_roof;
    sf::RectangleShape deco_wheel_fl;
    sf::RectangleShape deco_wheel_fr;
    sf::RectangleShape deco_wheel_bl;
    sf::RectangleShape deco_wheel_br;

    // Judul
    sf::Text title_text;
    sf::Text subtitle_text;

    // Tombol menu
    static constexpr int MENU_COUNT = 3;
    std::array<sf::RectangleShape, MENU_COUNT> btn_boxes;
    std::array<sf::Text, MENU_COUNT>           btn_labels;

    int  selected_index { 0 };
    bool confirmed      { false };
    int  target_state   { -999 };

    // Animasi garis jalan
    float stripe_offset { 0.0f };
    std::array<sf::RectangleShape, 5> road_stripes;

    void build_menu();
    void draw_car_deco(sf::RenderWindow & w);
    void highlight_selection();
};
