// ============================================================
//  Menu_State.cpp
//  Halaman utama: START, OPTION, EXIT
// ============================================================

#include "Menu_State.h"
#include "constants.h"
#include <cmath>

Menu_State::Menu_State()
{
    // ---- Font ----
    // Menggunakan built-in font SFML jika font file tidak tersedia
    // (Untuk produksi, ganti dengan path font .ttf Anda)
    if (!font.loadFromFile("assets/fonts/RacingSansOne-Regular.ttf"))
        font.loadFromFile("assets/fonts/arial.ttf");

    // ---- Latar belakang ----
    background.setSize({ (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT });
    background.setFillColor(sf::Color(20, 20, 35));   // biru gelap malam

    // ---- Jalan di tengah ----
    road.setSize({ ROAD_WIDTH, (float)WINDOW_HEIGHT });
    road.setPosition(ROAD_LEFT, 0);
    road.setFillColor(sf::Color(45, 45, 55));

    // ---- Garis tengah jalan (animasi) ----
    for (int i = 0; i < 5; ++i)
    {
        road_stripes[i].setSize({ 8, 50 });
        road_stripes[i].setFillColor(sf::Color(255, 220, 0, 200));
        road_stripes[i].setPosition(ROAD_LEFT + ROAD_WIDTH / 2.0f - 4,
                                    -60.0f + i * 130.0f);
    }

    build_menu();
}

void Menu_State::build_menu()
{
    // ---- Judul ----
    title_text.setFont(font);
    title_text.setString("RACING  CAR");
    title_text.setCharacterSize(56);
    title_text.setFillColor(sf::Color(255, 220, 0));
    title_text.setStyle(sf::Text::Bold);
    sf::FloatRect tb = title_text.getLocalBounds();
    title_text.setOrigin(tb.left + tb.width / 2, tb.top + tb.height / 2);
    title_text.setPosition(WINDOW_WIDTH / 2.0f, 110);

    subtitle_text.setFont(font);
    subtitle_text.setString("~ Press ENTER to select ~");
    subtitle_text.setCharacterSize(18);
    subtitle_text.setFillColor(sf::Color(180, 180, 200));
    sf::FloatRect sb = subtitle_text.getLocalBounds();
    subtitle_text.setOrigin(sb.left + sb.width / 2, sb.top + sb.height / 2);
    subtitle_text.setPosition(WINDOW_WIDTH / 2.0f, 168);

    // ---- Tombol: START, OPTION, EXIT ----
    const std::string labels[MENU_COUNT] = { "  START", " OPTION", "   EXIT" };
    const float btn_w = 200, btn_h = 55;
    const float start_y = 240;
    const float gap = 75;

    for (int i = 0; i < MENU_COUNT; ++i)
    {
        float y = start_y + i * gap;

        btn_boxes[i].setSize({ btn_w, btn_h });
        btn_boxes[i].setOrigin(btn_w / 2, btn_h / 2);
        btn_boxes[i].setPosition(WINDOW_WIDTH / 2.0f, y);
        btn_boxes[i].setOutlineThickness(3);

        btn_labels[i].setFont(font);
        btn_labels[i].setString(labels[i]);
        btn_labels[i].setCharacterSize(26);
        sf::FloatRect r = btn_labels[i].getLocalBounds();
        btn_labels[i].setOrigin(r.left + r.width / 2, r.top + r.height / 2);
        btn_labels[i].setPosition(WINDOW_WIDTH / 2.0f, y);
    }

    highlight_selection();
}

void Menu_State::highlight_selection()
{
    for (int i = 0; i < MENU_COUNT; ++i)
    {
        if (i == selected_index)
        {
            btn_boxes[i].setFillColor(sf::Color(255, 220, 0));
            btn_boxes[i].setOutlineColor(sf::Color(255, 255, 255));
            btn_labels[i].setFillColor(sf::Color(20, 20, 35));
            btn_labels[i].setStyle(sf::Text::Bold);
        }
        else
        {
            btn_boxes[i].setFillColor(sf::Color(60, 60, 80));
            btn_boxes[i].setOutlineColor(sf::Color(120, 120, 160));
            btn_labels[i].setFillColor(sf::Color(200, 200, 220));
            btn_labels[i].setStyle(sf::Text::Regular);
        }
    }
}

void Menu_State::update()
{
    // Animasi garis jalan mengalir ke bawah
    stripe_offset += 2.0f;
    if (stripe_offset > 130.0f) stripe_offset = 0.0f;

    for (int i = 0; i < 5; ++i)
        road_stripes[i].setPosition(ROAD_LEFT + ROAD_WIDTH / 2.0f - 4,
                                    -60.0f + i * 130.0f + stripe_offset);

    // Reset setelah state dieksekusi
    if (confirmed)
    {
        confirmed = false;
        next_state = target_state;
    }
    else
    {
        next_state = -999;
    }
}

void Menu_State::render(sf::RenderWindow & window)
{
    window.draw(background);
    window.draw(road);
    for (auto & s : road_stripes) window.draw(s);

    // Pinggir jalan
    sf::RectangleShape edge(sf::Vector2f(6, WINDOW_HEIGHT));
    edge.setFillColor(sf::Color(255, 220, 0));
    edge.setPosition(ROAD_LEFT, 0);
    window.draw(edge);
    edge.setPosition(ROAD_RIGHT - 6, 0);
    window.draw(edge);

    window.draw(title_text);
    window.draw(subtitle_text);

    for (int i = 0; i < MENU_COUNT; ++i)
    {
        window.draw(btn_boxes[i]);
        window.draw(btn_labels[i]);
    }

    // Panduan keyboard bawah
    sf::Text hint;
    hint.setFont(font);
    hint.setString("[W/S] Navigate    [Enter] Select");
    hint.setCharacterSize(15);
    hint.setFillColor(sf::Color(120, 120, 150));
    sf::FloatRect hr = hint.getLocalBounds();
    hint.setOrigin(hr.left + hr.width / 2, hr.top);
    hint.setPosition(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT - 35);
    window.draw(hint);
}

void Menu_State::handle_event(sf::Event const & e)
{
    if (e.type == sf::Event::KeyPressed)
    {
        if (e.key.code == sf::Keyboard::W || e.key.code == sf::Keyboard::Up)
        {
            selected_index = (selected_index - 1 + MENU_COUNT) % MENU_COUNT;
            highlight_selection();
        }
        else if (e.key.code == sf::Keyboard::S || e.key.code == sf::Keyboard::Down)
        {
            selected_index = (selected_index + 1) % MENU_COUNT;
            highlight_selection();
        }
        else if (e.key.code == sf::Keyboard::Enter)
        {
            confirmed = true;
            switch (selected_index)
            {
                case 0: target_state = GAME_STATE;   break;
                case 1: target_state = OPTION_STATE; break;
                case 2: target_state = EXIT_STATE;   break;
            }
        }
    }
}

int Menu_State::get_next_state()
{
    if (next_state == -999) return MENU_STATE;
    int s = next_state;
    next_state = -999;
    return s;
}
