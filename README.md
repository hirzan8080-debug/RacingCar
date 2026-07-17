# 🏎️ Racing Car — Game Balapan SFML

Game balapan sederhana berbasis **SFML 2.x** dengan C++17.
Menghindari rintangan sepanjang lintasan dan mencapai garis finish!

---

## 📁 Struktur File

```
RacingCar/
├── main.cpp           # Entry point
├── constants.h        # Semua konstanta global
├── State.h            # Abstract base class State
├── Game.h / .cpp      # Loop utama & state machine
├── Menu_State.h/.cpp  # Halaman utama (START, OPTION, EXIT)
├── Game_State.h/.cpp  # Inti gameplay
├── Option_State.h/.cpp# Halaman pengaturan
├── CMakeLists.txt     # Build sistem (CMake)
├── Makefile           # Build alternatif (Linux/macOS)
└── assets/
    ├── fonts/
    │   └── RacingSansOne-Regular.ttf  # (opsional, ada fallback)
    └── music/
        ├── turbo_groove.ogg
        ├── night_drive.ogg
        └── speed_rush.ogg
```

---

## 🛠️ Prasyarat

- **Compiler** : GCC 9+ / Clang 10+ / MSVC 2019+
- **SFML 2.5+** : [https://www.sfml-dev.org/download.php](https://www.sfml-dev.org/download.php)
- **CMake 3.16+** (opsional, alternatif pakai Makefile)

### Instalasi SFML

**Ubuntu/Debian:**
```bash
sudo apt install libsfml-dev
```

**macOS (Homebrew):**
```bash
brew install sfml
```

**Windows (vcpkg):**
```bash
vcpkg install sfml
```

---

## 🔨 Build & Jalankan

### Dengan CMake (direkomendasikan)
```bash
mkdir build && cd build
cmake ..
cmake --build .
./RacingCar
```

### Dengan Makefile (Linux/macOS)
```bash
make run
```

### Dengan g++ langsung
```bash
g++ -std=c++17 -O2 main.cpp Game.cpp Menu_State.cpp Game_State.cpp Option_State.cpp \
    -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system -o RacingCar
./RacingCar
```

---

## 🎮 Cara Bermain

### Halaman Utama
| Tombol       | Fungsi                |
|--------------|-----------------------|
| `W` / `↑`   | Pindah ke menu atas   |
| `S` / `↓`   | Pindah ke menu bawah  |
| `Enter`      | Pilih menu            |

### Dalam Game
| Tombol  | Fungsi                    |
|---------|---------------------------|
| `W`     | Gas / Maju ke depan       |
| `A`     | Gerak ke kiri             |
| `D`     | Gerak ke kanan            |
| `Esc`   | Kembali ke menu utama     |

### Halaman Options
| Tombol      | Fungsi                              |
|-------------|-------------------------------------|
| `Tab`       | Pindah fokus antar elemen           |
| `Enter`     | Konfirmasi / aktifkan pilihan       |
| `↑` / `↓`  | Pilih trek musik                    |
| `←` / `→`  | Atur volume (±5)                    |
| `Q` / `Esc` | Kembali ke menu utama              |

---

## 🏁 Alur Permainan

1. **Menu** → pilih **START**
2. **Countdown** `5 → 4 → 3 → 2 → 1 → GO!`
3. **Balapan** — tekan `W` untuk gas, hindari rintangan!
4. Jika **menabrak** → **GAME OVER**, kembali ke menu
5. Jika mencapai **garis finish** → skor ditampilkan, kembali ke menu

---

## 🎵 Musik (Opsional)

Simpan file musik dalam format `.ogg` di folder `assets/music/`:
- `turbo_groove.ogg`
- `night_drive.ogg`
- `speed_rush.ogg`

Jika file tidak ditemukan, game tetap berjalan normal tanpa musik.
Anda dapat menggunakan Audacity atau konverter online untuk membuat file .ogg.

---

## 🔤 Font (Opsional)

Simpan font `RacingSansOne-Regular.ttf` di `assets/fonts/`.
Font tersedia gratis di [Google Fonts](https://fonts.google.com/specimen/Racing+Sans+One).
Jika tidak ditemukan, SFML akan menggunakan font default bawaan sistem.

---

## 📐 Arsitektur

Game menggunakan pola **State Machine**:

```
main.cpp
  └── Game (loop utama)
        ├── Menu_State     ← Halaman utama
        ├── Game_State     ← Gameplay
        └── Option_State   ← Pengaturan
```

Setiap state mewarisi `State` (abstract) dengan metode:
- `update()` — logika per frame
- `render(window)` — menggambar ke layar
- `handle_event(event)` — input pengguna
- `get_next_state()` — sinyal perpindahan state

---

*Selamat bermain! 🏎️💨*
