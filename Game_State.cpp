// ============================================================
//  Game_State.cpp
//  Inti gameplay: countdown, balapan, obstacle, finish
// ============================================================

#include "Game_State.h"
#include "constants.h"
#include <cstdlib>
#include <cmath>
#include <sstream>
#include <iomanip>

// ----------------------------------------------------------------
// Konstruktor
// ----------------------------------------------------------------
Game_State::Game_State()
{
    if (!font.loadFromFile("assets/fonts/RacingSansOne-Regular.ttf"))
        font.loadFromFile("assets/fonts/arial.ttf");

    // Latar
    background.setSize({ (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT });
    background.setFillColor(sf::Color(20, 20, 35));

    road.setSize({ ROAD_WIDTH, (float)WINDOW_HEIGHT });
    road.setPosition(ROAD_LEFT, 0);
    road.setFillColor(sf::Color(45, 45, 55));

    // Garis stripe jalan
    for (int i = 0; i < 8; ++i)
    {
        road_stripes[i].setSize({ 8, 50 });
        road_stripes[i].setFillColor(sf::Color(255, 220, 0, 180));
        road_stripes[i].setPosition(ROAD_LEFT + ROAD_WIDTH / 2.0f - 4,
                                    -60.0f + i * 85.0f);
    }

    // Garis finish
    finish_line.setSize({ ROAD_WIDTH, 20 });
    finish_line.setPosition(ROAD_LEFT, FINISH_Y);
    // Pola kotak-kotak hitam putih
    finish_line.setFillColor(sf::Color(255, 255, 255));

    finish_label.setFont(font);
    finish_label.setString("FINISH");
    finish_label.setCharacterSize(18);
    finish_label.setFillColor(sf::Color(255, 220, 0));
    finish_label.setStyle(sf::Text::Bold);
    finish_label.setPosition(ROAD_LEFT + 10, FINISH_Y - 25);

    // Progress bar
    progress_bg.setSize({ 160, 14 });
    progress_bg.setPosition(WINDOW_WIDTH - 180, 15);
    progress_bg.setFillColor(sf::Color(50, 50, 70));
    progress_bg.setOutlineColor(sf::Color(120, 120, 160));
    progress_bg.setOutlineThickness(2);

    progress_fill.setSize({ 0, 14 });
    progress_fill.setPosition(WINDOW_WIDTH - 180, 15);
    progress_fill.setFillColor(sf::Color(80, 200, 120));

    progress_label.setFont(font);
    progress_label.setString("FINISH");
    progress_label.setCharacterSize(12);
    progress_label.setFillColor(sf::Color(200, 200, 220));
    progress_label.setPosition(WINDOW_WIDTH - 180, 32);

    // Overlay
    overlay_bg.setSize({ (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT });
    overlay_bg.setFillColor(sf::Color(0, 0, 0, 160));

    overlay_text.setFont(font);
    overlay_text.setCharacterSize(60);
    overlay_text.setStyle(sf::Text::Bold);

    overlay_sub.setFont(font);
    overlay_sub.setCharacterSize(22);
    overlay_sub.setFillColor(sf::Color(200, 200, 220));

    // Score & HUD
    score_text.setFont(font);
    score_text.setCharacterSize(18);
    score_text.setFillColor(sf::Color(255, 220, 100));

    hud_speed_text.setFont(font);
    hud_speed_text.setCharacterSize(14);
    hud_speed_text.setFillColor(sf::Color(180, 220, 255));

    // Countdown
    countdown_text.setFont(font);
    countdown_text.setCharacterSize(120);
    countdown_text.setStyle(sf::Text::Bold);

    reset_game();
}

// ----------------------------------------------------------------
// Reset / mulai ulang game
// ----------------------------------------------------------------
void Game_State::reset_game()
{
    car_x = CAR_START_X;
    car_y = CAR_START_Y;
    key_w = key_a = key_d = false;
    phase = PlayPhase::COUNTDOWN;
    countdown_num = 5;
    travel_distance = 0.0f;
    elapsed_race = 0.0f;
    score = 0;
    finish_visible = false;
    result_shown = false;
    show_flash = false;
    flash_timer = 0.0f;
    stripe_offset = 0.0f;

    init_obstacles();
    countdown_clock.restart();
    spawn_clock.restart();
}

// ----------------------------------------------------------------
void Game_State::init_obstacles()
{
    for (auto & obs : obstacles)
    {
        obs.active = false;

        obs.body.setSize({ OBS_WIDTH, OBS_HEIGHT });
        obs.body.setOutlineThickness(2);
        obs.body.setOutlineColor(sf::Color(0, 0, 0, 180));

        obs.top_bar.setSize({ OBS_WIDTH, 14 });
        obs.top_bar.setFillColor(sf::Color(0, 0, 0, 120));
    }
}

// ----------------------------------------------------------------
sf::Color Game_State::random_car_color()
{
    const sf::Color palette[] = {
        sf::Color(220, 50, 50),   // merah
        sf::Color(50, 100, 220),  // biru
        sf::Color(50, 180, 80),   // hijau
        sf::Color(200, 120, 30),  // oranye
        sf::Color(160, 60, 200),  // ungu
    };
    return palette[std::rand() % 5];
}

// ----------------------------------------------------------------
void Game_State::place_obstacle_randomly(Obstacle & obs)
{
    // Lane kiri, tengah, kanan
    const float lanes[3] = {
        ROAD_LEFT + 30,
        ROAD_LEFT + ROAD_WIDTH / 2.0f - OBS_WIDTH / 2.0f,
        ROAD_RIGHT - OBS_WIDTH - 30
    };
    int lane = std::rand() % 3;
    obs.body.setPosition(lanes[lane], -OBS_HEIGHT - 20);
    obs.top_bar.setPosition(lanes[lane], -OBS_HEIGHT - 20);
    obs.body.setFillColor(random_car_color());
    obs.active = true;
}

// ----------------------------------------------------------------
void Game_State::spawn_obstacle()
{
    if (spawn_clock.getElapsedTime().asSeconds() < spawn_interval) return;
    spawn_clock.restart();

    for (auto & obs : obstacles)
    {
        if (!obs.active)
        {
            place_obstacle_randomly(obs);
            // Percepat spawn seiring waktu
            spawn_interval = std::max(0.7f, spawn_interval - 0.02f);
            break;
        }
    }
}

// ----------------------------------------------------------------
// Update countdown
// ----------------------------------------------------------------
void Game_State::update_countdown()
{
    float t = countdown_clock.getElapsedTime().asSeconds();
    int new_num = 5 - (int)t;

    if (new_num <= 0)
    {
        // Mulai balapan!
        phase = PlayPhase::RACING;
        race_clock.restart();
        spawn_interval = 1.8f;
    }
    else
    {
        countdown_num = new_num;
    }
}

// ----------------------------------------------------------------
// Update racing
// ----------------------------------------------------------------
void Game_State::update_racing()
{
    float dt = 1.0f / fps;
    elapsed_race = race_clock.getElapsedTime().asSeconds();
    score = (int)(elapsed_race * SCORE_PER_SECOND);

    // ---- Gerak mobil ----
    if (key_a)
        car_x -= CAR_SPEED_H * dt;
    if (key_d)
        car_x += CAR_SPEED_H * dt;

    // Batasi agar tidak keluar jalur
    if (car_x < ROAD_LEFT + 5)              car_x = ROAD_LEFT + 5;
    if (car_x + CAR_WIDTH > ROAD_RIGHT - 5) car_x = ROAD_RIGHT - 5 - CAR_WIDTH;

    // Gerakan maju (jika W ditekan)
    if (key_w)
        travel_distance += CAR_SPEED_V * dt;

    // Stripe jalan bergerak semakin cepat saat W ditekan
    update_stripes(dt);

    // ---- Gerak obstacle ke bawah ----
    for (auto & obs : obstacles)
    {
        if (!obs.active) continue;
        float speed = key_w ? OBS_SPEED : OBS_SPEED * 0.3f;
        obs.body.move(0, speed * dt);
        obs.top_bar.move(0, speed * dt);
        obs.top_bar.setPosition(obs.body.getPosition());

        if (obs.body.getPosition().y > WINDOW_HEIGHT + 10)
            obs.active = false;
    }

    spawn_obstacle();
    check_collision();
    check_finish();

    // Update progress bar
    float pct = std::min(1.0f, travel_distance / finish_distance);
    progress_fill.setSize({ 160.0f * pct, 14 });

    // Tampilkan garis finish ketika sudah hampir sampai
    if (travel_distance >= finish_distance * 0.85f)
        finish_visible = true;
}

// ----------------------------------------------------------------
void Game_State::update_stripes(float dt)
{
    float speed = key_w ? OBS_SPEED : OBS_SPEED * 0.3f;
    stripe_offset += speed * dt;
    if (stripe_offset > 85.0f) stripe_offset = 0.0f;

    for (int i = 0; i < 8; ++i)
        road_stripes[i].setPosition(ROAD_LEFT + ROAD_WIDTH / 2.0f - 4,
                                    -60.0f + i * 85.0f + stripe_offset);
}

// ----------------------------------------------------------------
void Game_State::check_collision()
{
    sf::FloatRect car_bounds(car_x + 4, car_y + 4, CAR_WIDTH - 8, CAR_HEIGHT - 8);

    for (auto & obs : obstacles)
    {
        if (!obs.active) continue;
        sf::FloatRect obs_bounds = obs.body.getGlobalBounds();
        obs_bounds.left  += 4; obs_bounds.width  -= 8;
        obs_bounds.top   += 4; obs_bounds.height -= 8;

        if (car_bounds.intersects(obs_bounds))
        {
            phase = PlayPhase::GAME_OVER;
            show_flash = true;
            flash_timer = 0.3f;
            result_clock.restart();
        }
    }
}

// ----------------------------------------------------------------
void Game_State::check_finish()
{
    if (travel_distance >= finish_distance)
    {
        phase = PlayPhase::FINISHED;
        score = (int)(elapsed_race * SCORE_PER_SECOND) + 500;  // bonus finish
        result_clock.restart();
    }
}

// ----------------------------------------------------------------
// Update utama
// ----------------------------------------------------------------
void Game_State::update()
{
    switch (phase)
    {
        case PlayPhase::COUNTDOWN:
            update_countdown();
            break;

        case PlayPhase::RACING:
            update_racing();
            break;

        case PlayPhase::GAME_OVER:
        case PlayPhase::FINISHED:
            // Efek flash saat tabrakan
            if (show_flash)
            {
                flash_timer -= 1.0f / fps;
                if (flash_timer <= 0) show_flash = false;
            }
            // Pindah ke menu setelah 3 detik
            if (!result_shown && result_clock.getElapsedTime().asSeconds() > 3.0f)
            {
                result_shown = true;
                next_state = MENU_STATE;
            }
            break;
    }
}

// ----------------------------------------------------------------
// Render
// ----------------------------------------------------------------
void Game_State::render(sf::RenderWindow & window)
{
    window.draw(background);
    window.draw(road);

    // Stripes
    for (auto & s : road_stripes) window.draw(s);

    // Pinggir jalan
    sf::RectangleShape edge({ 6, (float)WINDOW_HEIGHT });
    edge.setFillColor(sf::Color(255, 220, 0));
    edge.setPosition(ROAD_LEFT, 0);
    window.draw(edge);
    edge.setPosition(ROAD_RIGHT - 6, 0);
    window.draw(edge);

    // Garis finish (hanya muncul saat dekat)
    if (finish_visible || phase == PlayPhase::FINISHED)
    {
        // Pola kotak hitam-putih untuk garis finish
        for (int i = 0; i < 10; ++i)
        {
            sf::RectangleShape sq({ ROAD_WIDTH / 10.0f, 20 });
            sq.setPosition(ROAD_LEFT + i * (ROAD_WIDTH / 10.0f), FINISH_Y);
            sq.setFillColor((i % 2 == 0) ? sf::Color::White : sf::Color::Black);
            window.draw(sq);
        }
        window.draw(finish_label);
    }

    // Obstacle
    for (auto & obs : obstacles)
    {
        if (!obs.active) continue;
        window.draw(obs.body);
        window.draw(obs.top_bar);
        // Lampu belakang merah
        sf::RectangleShape tail_l({ 6, 5 });
        sf::RectangleShape tail_r({ 6, 5 });
        auto pos = obs.body.getPosition();
        tail_l.setPosition(pos.x + 3, pos.y + OBS_HEIGHT - 8);
        tail_r.setPosition(pos.x + OBS_WIDTH - 9, pos.y + OBS_HEIGHT - 8);
        tail_l.setFillColor(sf::Color(255, 60, 60));
        tail_r.setFillColor(sf::Color(255, 60, 60));
        window.draw(tail_l);
        window.draw(tail_r);
    }

    // Mobil pemain
    draw_car(window);

    // HUD
    draw_hud(window);

    // ---- Overlay Countdown ----
    if (phase == PlayPhase::COUNTDOWN)
    {
        window.draw(overlay_bg);
        countdown_text.setString(
            countdown_num > 0 ? std::to_string(countdown_num) : "GO!");
        countdown_text.setFillColor(
            countdown_num > 0 ? sf::Color(255, 220, 0) : sf::Color(100, 255, 120));
        sf::FloatRect ct = countdown_text.getLocalBounds();
        countdown_text.setOrigin(ct.left + ct.width / 2, ct.top + ct.height / 2);
        countdown_text.setPosition(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f);
        window.draw(countdown_text);
    }

    // ---- Overlay Game Over ----
    if (phase == PlayPhase::GAME_OVER)
    {
        if (show_flash)
        {
            sf::RectangleShape flash({ (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT });
            flash.setFillColor(sf::Color(255, 50, 50, 150));
            window.draw(flash);
        }
        window.draw(overlay_bg);

        overlay_text.setString("GAME OVER!");
        overlay_text.setFillColor(sf::Color(220, 50, 50));
        sf::FloatRect r1 = overlay_text.getLocalBounds();
        overlay_text.setOrigin(r1.left + r1.width / 2, r1.top + r1.height / 2);
        overlay_text.setPosition(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f - 50);
        window.draw(overlay_text);

        overlay_sub.setString("Kamu menabrak rintangan!\nKembali ke menu dalam 3 detik...");
        sf::FloatRect r2 = overlay_sub.getLocalBounds();
        overlay_sub.setOrigin(r2.left + r2.width / 2, r2.top);
        overlay_sub.setPosition(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f + 20);
        window.draw(overlay_sub);
    }

    // ---- Overlay Menang ----
    if (phase == PlayPhase::FINISHED)
    {
        window.draw(overlay_bg);

        overlay_text.setString("FINISH!");
        overlay_text.setFillColor(sf::Color(255, 220, 0));
        sf::FloatRect r1 = overlay_text.getLocalBounds();
        overlay_text.setOrigin(r1.left + r1.width / 2, r1.top + r1.height / 2);
        overlay_text.setPosition(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f - 70);
        window.draw(overlay_text);

        std::ostringstream oss;
        oss << "SKOR ANDA: " << score << "\n"
            << "Waktu: " << std::fixed << std::setprecision(1)
            << elapsed_race << " detik\n\n"
            << "Kembali ke menu dalam 3 detik...";
        overlay_sub.setString(oss.str());
        overlay_sub.setFillColor(sf::Color(200, 255, 200));
        sf::FloatRect r2 = overlay_sub.getLocalBounds();
        overlay_sub.setOrigin(r2.left + r2.width / 2, r2.top);
        overlay_sub.setPosition(WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f - 10);
        window.draw(overlay_sub);
    }
}

// ----------------------------------------------------------------
void Game_State::draw_car(sf::RenderWindow & w)
{
    // Badan utama – merah
    car_body.setSize({ CAR_WIDTH, CAR_HEIGHT });
    car_body.setPosition(car_x, car_y);
    car_body.setFillColor(sf::Color(220, 40, 40));
    car_body.setOutlineColor(sf::Color(150, 20, 20));
    car_body.setOutlineThickness(2);
    w.draw(car_body);

    // Atap
    car_roof.setSize({ CAR_WIDTH - 10, CAR_HEIGHT * 0.35f });
    car_roof.setPosition(car_x + 5, car_y + CAR_HEIGHT * 0.2f);
    car_roof.setFillColor(sf::Color(180, 30, 30));
    w.draw(car_roof);

    // Kaca depan
    sf::RectangleShape windshield({ CAR_WIDTH - 16, 16 });
    windshield.setPosition(car_x + 8, car_y + 8);
    windshield.setFillColor(sf::Color(150, 200, 255, 200));
    w.draw(windshield);

    // Lampu depan
    sf::RectangleShape hl({ 8, 5 });
    hl.setFillColor(sf::Color(255, 255, 180));
    hl.setPosition(car_x + 3, car_y + 3);
    w.draw(hl);
    hl.setPosition(car_x + CAR_WIDTH - 11, car_y + 3);
    w.draw(hl);

    // Lampu belakang
    hl.setFillColor(sf::Color(255, 60, 60));
    hl.setPosition(car_x + 3, car_y + CAR_HEIGHT - 8);
    w.draw(hl);
    hl.setPosition(car_x + CAR_WIDTH - 11, car_y + CAR_HEIGHT - 8);
    w.draw(hl);

    // Roda
    auto draw_wheel = [&](float wx, float wy) {
        sf::RectangleShape wh({ 10, 18 });
        wh.setFillColor(sf::Color(30, 30, 30));
        wh.setOutlineColor(sf::Color(80, 80, 80));
        wh.setOutlineThickness(1);
        wh.setPosition(wx, wy);
        w.draw(wh);
    };
    draw_wheel(car_x - 8, car_y + 10);
    draw_wheel(car_x + CAR_WIDTH - 2, car_y + 10);
    draw_wheel(car_x - 8, car_y + CAR_HEIGHT - 26);
    draw_wheel(car_x + CAR_WIDTH - 2, car_y + CAR_HEIGHT - 26);
}

// ----------------------------------------------------------------
void Game_State::draw_hud(sf::RenderWindow & w)
{
    // Panel kiri atas
    sf::RectangleShape hud_panel({ 130, 75 });
    hud_panel.setPosition(8, 8);
    hud_panel.setFillColor(sf::Color(20, 20, 35, 200));
    hud_panel.setOutlineColor(sf::Color(80, 80, 110));
    hud_panel.setOutlineThickness(1);
    w.draw(hud_panel);

    score_text.setString("SKOR: " + std::to_string(score));
    score_text.setPosition(15, 14);
    w.draw(score_text);

    std::ostringstream ts;
    ts << "WAKTU: " << std::fixed << std::setprecision(1) << elapsed_race << "s";
    hud_speed_text.setString(ts.str());
    hud_speed_text.setPosition(15, 38);
    w.draw(hud_speed_text);

    std::string spd_str = key_w ? "GAS: ON " : "GAS: OFF";
    sf::Text spd_lbl;
    spd_lbl.setFont(font);
    spd_lbl.setString(spd_str);
    spd_lbl.setCharacterSize(14);
    spd_lbl.setFillColor(key_w ? sf::Color(100, 255, 100) : sf::Color(160, 160, 180));
    spd_lbl.setPosition(15, 58);
    w.draw(spd_lbl);

    // Progress bar kanan atas
    w.draw(progress_bg);
    w.draw(progress_fill);
    w.draw(progress_label);

    // Panduan kontrol kanan bawah
    sf::Text ctrl_hint;
    ctrl_hint.setFont(font);
    ctrl_hint.setString("[W] Gas   [A] Kiri   [D] Kanan\n[Esc] Menu");
    ctrl_hint.setCharacterSize(13);
    ctrl_hint.setFillColor(sf::Color(100, 100, 130));
    sf::FloatRect ch = ctrl_hint.getLocalBounds();
    ctrl_hint.setOrigin(ch.left + ch.width, ch.top + ch.height);
    ctrl_hint.setPosition(WINDOW_WIDTH - 10, WINDOW_HEIGHT - 10);
    w.draw(ctrl_hint);
}

// ----------------------------------------------------------------
void Game_State::handle_event(sf::Event const & e)
{
    if (e.type == sf::Event::KeyPressed)
    {
        switch (e.key.code)
        {
            case sf::Keyboard::W: key_w = true;  break;
            case sf::Keyboard::A: key_a = true;  break;
            case sf::Keyboard::D: key_d = true;  break;
            case sf::Keyboard::Escape:
                next_state = MENU_STATE;
                break;
            default: break;
        }
    }
    else if (e.type == sf::Event::KeyReleased)
    {
        switch (e.key.code)
        {
            case sf::Keyboard::W: key_w = false; break;
            case sf::Keyboard::A: key_a = false; break;
            case sf::Keyboard::D: key_d = false; break;
            default: break;
        }
    }
}

// ----------------------------------------------------------------
int Game_State::get_next_state()
{
    if (next_state == -999) return GAME_STATE;
    int s = next_state;
    next_state = -999;
    reset_game();   // siapkan ulang untuk permainan berikutnya
    return s;
}
