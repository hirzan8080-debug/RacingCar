#pragma once

// ============================================================
//  Option_State.h
//  Halaman opsi: Info Kontrol, Pengaturan Musik, Kembali
// ============================================================

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <array>
#include <string>
#include "State.h"

class Option_State : public State
{
public:
    Option_State();

    void update()                           override;
    void render(sf::RenderWindow & window)  override;
    void handle_event(sf::Event const & e)  override;
    int  get_next_state()                   override;

private:
    sf::Font  font;

    // Latar
    sf::RectangleShape background;
    sf::RectangleShape panel;

    // Judul
    sf::Text title_text;

    // ---- Bagian 1: Info Kontrol ----
    sf::Text section1_title;
    std::array<sf::Text, 3> control_texts;

    // ---- Bagian 2: Pengaturan Musik ----
    sf::Text section2_title;
    sf::Text music_name_text;
    sf::Text volume_label;
    sf::RectangleShape volume_bar_bg;
    sf::RectangleShape volume_bar_fill;
    sf::Text volume_value_text;

    // Daftar "musik" (simulasi nama trek)
    static constexpr int TRACK_COUNT = 3;
    std::array<std::string, TRACK_COUNT> track_names;
    int  current_track  { 0 };
    int  volume_level   { 70 };   // 0 – 100

    // Pemilihan fokus UI (kontrol, musik, volume, kembali)
    // focus: 0=music_prev, 1=music_next, 2=volume_down, 3=volume_up, 4=back
    int  focus_item     { 4 };    // mulai di tombol Kembali

    // Tombol navigasi
    sf::RectangleShape btn_track_prev;
    sf::RectangleShape btn_track_next;
    sf::Text           btn_track_prev_lbl;
    sf::Text           btn_track_next_lbl;

    sf::RectangleShape btn_vol_down;
    sf::RectangleShape btn_vol_up;
    sf::Text           btn_vol_down_lbl;
    sf::Text           btn_vol_up_lbl;

    // Tombol Kembali
    sf::RectangleShape btn_back;
    sf::Text           btn_back_lbl;

    // Musik SFML
    sf::Music music;
    bool music_loaded { false };

    void build_ui();
    void update_volume_bar();
    void update_music_display();
    void highlight_focus();
    void try_load_music();
};
