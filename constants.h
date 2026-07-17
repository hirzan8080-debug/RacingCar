#pragma once

// ============================================================
//  constants.h
//  Semua konstanta global untuk game Racing Car
// ============================================================

// ---------- State IDs ----------
constexpr int MENU_STATE      = 0;
constexpr int GAME_STATE      = 1;
constexpr int OPTION_STATE    = 2;
constexpr int GAMEOVER_STATE  = 3;
constexpr int WIN_STATE       = 4;
constexpr int EXIT_STATE      = -1;

// ---------- Window ----------
constexpr unsigned WINDOW_WIDTH  = 800;
constexpr unsigned WINDOW_HEIGHT = 600;

// ---------- Frame rate ----------
constexpr float fps = 60.0f;

// ---------- Track / road ----------
constexpr float ROAD_LEFT    = 200.0f;   // batas kiri jalur
constexpr float ROAD_RIGHT   = 600.0f;   // batas kanan jalur
constexpr float ROAD_WIDTH   = 400.0f;

// ---------- Car ----------
constexpr float CAR_WIDTH    = 40.0f;
constexpr float CAR_HEIGHT   = 70.0f;
constexpr float CAR_START_X  = ROAD_LEFT + ROAD_WIDTH / 2.0f - CAR_WIDTH / 2.0f;
constexpr float CAR_START_Y  = 480.0f;
constexpr float CAR_SPEED_H  = 180.0f;   // horizontal (kiri/kanan)
constexpr float CAR_SPEED_V  = 160.0f;   // vertikal (maju)

// ---------- Obstacle ----------
constexpr float OBS_WIDTH    = 40.0f;
constexpr float OBS_HEIGHT   = 60.0f;
constexpr float OBS_SPEED    = 250.0f;   // kecepatan obstacle turun
constexpr int   MAX_OBSTACLES = 6;

// ---------- Finish ----------
constexpr float FINISH_Y     = 80.0f;    // posisi Y garis finish di layar

// ---------- Countdown ----------
constexpr float COUNTDOWN_DURATION = 1.0f;  // detik per angka

// ---------- Scoring ----------
constexpr int   SCORE_PER_SECOND = 10;
