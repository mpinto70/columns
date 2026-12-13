add_subdirectory (SDL)

add_executable (
    columns
    columns.cpp
)

find_package(Threads REQUIRED)

target_link_libraries (
    columns
    columns_SDL
    Threads::Threads
    graphics_SDL
    input_SDL
    gui
    game
    piece
    state
    util
)
