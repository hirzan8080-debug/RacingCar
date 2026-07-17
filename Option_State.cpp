// ============================================================
//  Option_State.cpp
//  Halaman opsi: Info Kontrol, Pengaturan Musik, Kembali
// ============================================================

#include "Option_State.h"
#include "constants.h"

Option_State::Option_State()
{
    if (!font.loadFromFile("assets/fonts/RacingSansOne-Regular.ttf"))
        font.loadFromFile("assets/fonts/arial.ttf");

    // Nama trek
    track_names[0] = "Turbo Groove";
    track_names[1] = "Night Drive";
    track_names[2] = "Speed Rush";

    build_ui();
    try_load_music();
}

void Option_State::try_load_music()
{
    // Coba muat trek pertama; SFML Music stream dari file
    // Ganti path sesuai file .ogg/.wav Anda di folder assets/music/
    std::string paths[TRACK_COUNT] = {
        "assets/music/turbo_groove.ogg",
        "assets/music/night_drive.ogg",
        "assets/music/speed_rush.ogg"
    };
    music_loaded = music.openFromFile(paths[current_track]);
    if (music_loaded)
    {
        music.setLoop(true);
        music.setVolume((float)volume_level);
        music.play();
    }
}

void Option_State::build_ui()
{
    // Latar
    background.setSize({ (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT });
    background.setFillColor(sf::Color(20, 20, 35));

    panel.setSize({ 560, 440 });
    panel.setOrigin(280, 220);
    panel.setPosition(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f);
    panel.setFillColor(sf::Color(35, 35, 55));
    panel.setOutlineColor(sf::Color(255, 220, 0));
    panel.setOutlineThickness(3);

    // Judul halaman
    title_text.setFont(font);
    title_text.setString("OPTIONS");
    title_text.setCharacterSize(40);
    title_text.setFillColor(sf::Color(255, 220, 0));
    title_text.setStyle(sf::Text::Bold);
    sf::FloatRect tb = title_text.getLocalBounds();
    title_text.setOrigin(tb.left + tb.width / 2, tb.top);
    title_text.setPosition(WINDOW_WIDTH / 2.0f, 75);

    // ---- Seksi 1: Kontrol ----
    section1_title.setFont(font);
    section1_title.setString("[ 1. INFO KONTROL ]");
    section1_title.setCharacterSize(20);
    section1_title.setFillColor(sf::Color(100, 200, 255));
    section1_title.setPosition(130, 140);

    const std::string ctrl_str[3] = {
        "  [W]  -  Maju (Gas)",
        "  [A]  -  Gerak ke Kiri",
        "  [D]  -  Gerak ke Kanan"
    };
    for (int i = 0; i < 3; ++i)
    {
        control_texts[i].setFont(font);
        control_texts[i].setString(ctrl_str[i]);
        control_texts[i].setCharacterSize(17);
        control_texts[i].setFillColor(sf::Color(210, 210, 230));
        control_texts[i].setPosition(145, 168 + i * 26);
    }

    // ---- Seksi 2: Musik ----
    section2_title.setFont(font);
    section2_title.setString("[ 2. PENGATURAN MUSIK ]");
    section2_title.setCharacterSize(20);
    section2_title.setFillColor(sf::Color(100, 200, 255));
    section2_title.setPosition(130, 255);

    // Tombol pilih trek
    btn_track_prev.setSize({ 32, 32 });
    btn_track_prev.setPosition(145, 285);
    btn_track_prev.setFillColor(sf::Color(70, 70, 100));
    btn_track_prev.setOutlineThickness(2);

    btn_track_prev_lbl.setFont(font);
    btn_track_prev_lbl.setString("<");
    btn_track_prev_lbl.setCharacterSize(22);
    btn_track_prev_lbl.setFillColor(sf::Color::White);
    btn_track_prev_lbl.setPosition(153, 286);

    btn_track_next.setSize({ 32, 32 });
    btn_track_next.setPosition(540, 285);
    btn_track_next.setFillColor(sf::Color(70, 70, 100));
    btn_track_next.setOutlineThickness(2);

    btn_track_next_lbl.setFont(font);
    btn_track_next_lbl.setString(">");
    btn_track_next_lbl.setCharacterSize(22);
    btn_track_next_lbl.setFillColor(sf::Color::White);
    btn_track_next_lbl.setPosition(549, 286);

    music_name_text.setFont(font);
    music_name_text.setCharacterSize(19);
    music_name_text.setFillColor(sf::Color(255, 220, 100));
    update_music_display();

    // Volume bar
    volume_label.setFont(font);
    volume_label.setString("Volume:");
    volume_label.setCharacterSize(17);
    volume_label.setFillColor(sf::Color(200, 200, 220));
    volume_label.setPosition(145, 335);

    btn_vol_down.setSize({ 32, 32 });
    btn_vol_down.setPosition(220, 330);
    btn_vol_down.setFillColor(sf::Color(70, 70, 100));
    btn_vol_down.setOutlineThickness(2);

    btn_vol_down_lbl.setFont(font);
    btn_vol_down_lbl.setString("-");
    btn_vol_down_lbl.setCharacterSize(28);
    btn_vol_down_lbl.setFillColor(sf::Color::White);
    btn_vol_down_lbl.setPosition(228, 326);

    volume_bar_bg.setSize({ 220, 18 });
    volume_bar_bg.setPosition(262, 339);
    volume_bar_bg.setFillColor(sf::Color(50, 50, 70));
    volume_bar_bg.setOutlineColor(sf::Color(120, 120, 160));
    volume_bar_bg.setOutlineThickness(2);

    volume_bar_fill.setSize({ 0, 18 });
    volume_bar_fill.setPosition(262, 339);
    volume_bar_fill.setFillColor(sf::Color(80, 200, 120));

    btn_vol_up.setSize({ 32, 32 });
    btn_vol_up.setPosition(490, 330);
    btn_vol_up.setFillColor(sf::Color(70, 70, 100));
    btn_vol_up.setOutlineThickness(2);

    btn_vol_up_lbl.setFont(font);
    btn_vol_up_lbl.setString("+");
    btn_vol_up_lbl.setCharacterSize(24);
    btn_vol_up_lbl.setFillColor(sf::Color::White);
    btn_vol_up_lbl.setPosition(498, 330);

    volume_value_text.setFont(font);
    volume_value_text.setCharacterSize(16);
    volume_value_text.setFillColor(sf::Color(200, 255, 200));
    volume_value_text.setPosition(533, 337);
    update_volume_bar();

    // ---- Tombol Kembali ----
    btn_back.setSize({ 180, 48 });
    btn_back.setOrigin(90, 24);
    btn_back.setPosition(WINDOW_WIDTH / 2.0f, 435);
    btn_back.setFillColor(sf::Color(255, 220, 0));
    btn_back.setOutlineThickness(2);

    btn_back_lbl.setFont(font);
    btn_back_lbl.setString("KEMBALI");
    btn_back_lbl.setCharacterSize(22);
    btn_back_lbl.setFillColor(sf::Color(20, 20, 35));
    btn_back_lbl.setStyle(sf::Text::Bold);
    sf::FloatRect blr = btn_back_lbl.getLocalBounds();
    btn_back_lbl.setOrigin(blr.left + blr.width / 2, blr.top + blr.height / 2);
    btn_back_lbl.setPosition(WINDOW_WIDTH / 2.0f, 435);

    highlight_focus();
}

void Option_State::update_music_display()
{
    std::string display = "Musik: " + track_names[current_track];
    music_name_text.setString(display);
    sf::FloatRect r = music_name_text.getLocalBounds();
    music_name_text.setOrigin(r.left + r.width / 2, r.top);
    music_name_text.setPosition(WINDOW_WIDTH / 2.0f, 288);
}

void Option_State::update_volume_bar()
{
    float fill_w = (volume_level / 100.0f) * 220.0f;
    volume_bar_fill.setSize({ fill_w, 18 });
    volume_value_text.setString(std::to_string(volume_level) + "%");
}

void Option_State::highlight_focus()
{
    // Reset semua ke default
    btn_track_prev.setOutlineColor(sf::Color(120, 120, 160));
    btn_track_next.setOutlineColor(sf::Color(120, 120, 160));
    btn_vol_down.setOutlineColor(sf::Color(120, 120, 160));
    btn_vol_up.setOutlineColor(sf::Color(120, 120, 160));
    btn_back.setFillColor(sf::Color(255, 220, 0));
    btn_back.setOutlineColor(sf::Color::Transparent);

    sf::Color hl(255, 220, 0);
    switch (focus_item)
    {
        case 0: btn_track_prev.setOutlineColor(hl); break;
        case 1: btn_track_next.setOutlineColor(hl); break;
        case 2: btn_vol_down.setOutlineColor(hl);   break;
        case 3: btn_vol_up.setOutlineColor(hl);     break;
        case 4:
            btn_back.setFillColor(sf::Color(255, 240, 60));
            btn_back.setOutlineColor(hl);
            break;
    }
}

void Option_State::update()
{
    // Tidak ada logika update khusus di option state
}

void Option_State::render(sf::RenderWindow & window)
{
    window.draw(background);
    window.draw(panel);
    window.draw(title_text);

    // Divider
    sf::RectangleShape divider({ 530, 2 });
    divider.setFillColor(sf::Color(80, 80, 110));
    divider.setPosition(135, 132);
    window.draw(divider);
    divider.setPosition(135, 250);
    window.draw(divider);
    divider.setPosition(135, 380);
    window.draw(divider);

    // Seksi 1
    window.draw(section1_title);
    for (auto & ct : control_texts) window.draw(ct);

    // Seksi 2
    window.draw(section2_title);
    window.draw(btn_track_prev);
    window.draw(btn_track_prev_lbl);
    window.draw(music_name_text);
    window.draw(btn_track_next);
    window.draw(btn_track_next_lbl);

    window.draw(volume_label);
    window.draw(btn_vol_down);
    window.draw(btn_vol_down_lbl);
    window.draw(volume_bar_bg);
    window.draw(volume_bar_fill);
    window.draw(btn_vol_up);
    window.draw(btn_vol_up_lbl);
    window.draw(volume_value_text);

    // Tombol kembali
    window.draw(btn_back);
    window.draw(btn_back_lbl);

    // Panduan navigasi
    sf::Text hint;
    hint.setFont(font);
    hint.setString("[Tab] Pindah Fokus    [Enter] Konfirmasi    [Q] Kembali");
    hint.setCharacterSize(13);
    hint.setFillColor(sf::Color(100, 100, 130));
    sf::FloatRect hr = hint.getLocalBounds();
    hint.setOrigin(hr.left + hr.width / 2, hr.top);
    hint.setPosition(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT - 28);
    window.draw(hint);
}

void Option_State::handle_event(sf::Event const & e)
{
    if (e.type == sf::Event::KeyPressed)
    {
        switch (e.key.code)
        {
            // Navigasi fokus dengan Tab
            case sf::Keyboard::Tab:
                focus_item = (focus_item + 1) % 5;
                highlight_focus();
                break;

            // Konfirmasi dengan Enter
            case sf::Keyboard::Enter:
                if (focus_item == 4)  // Kembali
                {
                    if (music_loaded) music.stop();
                    next_state = MENU_STATE;
                }
                else if (focus_item == 0)  // Trek sebelumnya
                {
                    current_track = (current_track - 1 + TRACK_COUNT) % TRACK_COUNT;
                    update_music_display();
                }
                else if (focus_item == 1)  // Trek berikutnya
                {
                    current_track = (current_track + 1) % TRACK_COUNT;
                    update_music_display();
                }
                else if (focus_item == 2)  // Volume turun
                {
                    volume_level = std::max(0, volume_level - 10);
                    if (music_loaded) music.setVolume((float)volume_level);
                    update_volume_bar();
                }
                else if (focus_item == 3)  // Volume naik
                {
                    volume_level = std::min(100, volume_level + 10);
                    if (music_loaded) music.setVolume((float)volume_level);
                    update_volume_bar();
                }
                break;

            // Shortcut cepat volume dengan arrow
            case sf::Keyboard::Left:
                volume_level = std::max(0, volume_level - 5);
                if (music_loaded) music.setVolume((float)volume_level);
                update_volume_bar();
                break;
            case sf::Keyboard::Right:
                volume_level = std::min(100, volume_level + 5);
                if (music_loaded) music.setVolume((float)volume_level);
                update_volume_bar();
                break;

            // Shortcut pilih trek dengan Up/Down
            case sf::Keyboard::Up:
                current_track = (current_track - 1 + TRACK_COUNT) % TRACK_COUNT;
                update_music_display();
                break;
            case sf::Keyboard::Down:
                current_track = (current_track + 1) % TRACK_COUNT;
                update_music_display();
                break;

            // Tombol Q atau Escape untuk kembali cepat
            case sf::Keyboard::Q:
            case sf::Keyboard::Escape:
                if (music_loaded) music.stop();
                next_state = MENU_STATE;
                break;

            default: break;
        }
    }
}

int Option_State::get_next_state()
{
    if (next_state == -999) return OPTION_STATE;
    int s = next_state;
    next_state = -999;
    return s;
}
