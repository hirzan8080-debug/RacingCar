cmake_minimum_required(VERSION 3.16)
project(RacingCar LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- Cari SFML ----
find_package(SFML 2.5 COMPONENTS graphics window audio system REQUIRED)

# ---- File sumber ----
set(SOURCES
    main.cpp
    Game.cpp
    Menu_State.cpp
    Game_State.cpp
    Option_State.cpp
)

add_executable(RacingCar ${SOURCES})

target_link_libraries(RacingCar
    sfml-graphics
    sfml-window
    sfml-audio
    sfml-system
)

# ---- Salin folder assets ke build dir ----
add_custom_command(TARGET RacingCar POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:RacingCar>/assets
    COMMENT "Menyalin folder assets ke direktori build..."
)
