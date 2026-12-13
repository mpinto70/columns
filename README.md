# columns

Columns is a Tetris variant. In this game, all pieces are composed of 3
(*piece::PIECE_SIZE*) straight vertical tiles. Each tile has a color. To
eliminate tiles from the board it is necessary to gather at least 3 tiles of the
same color in a straight line in any direction (horizontal, vertical or
diagonal).

The pieces don't rotate on the plane of the game, thus they always fall in
vertical position. What the player can do is rotate the colors with up and down
arrow.

Try it out, it is simple and fun.

## Building

From the repository root:

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build/test
./build/src/columns/columns
```

### Dependencies

Use CMake 3.28 or newer and a C++20 compiler. CMake uses compatible installed
SDL3 and SDL3_ttf packages when available, or downloads SDL 3.4.22 and SDL_ttf
3.2.2 as needed. No SDL2 or system-wide SDL3 installation is required.

When building SDL from source on Linux, install the development headers for your
display backend (for example, `libx11-dev` and `libxext-dev` on Debian).
Building SDL_ttf from source requires FreeType development headers
(`libfreetype-dev` on Debian). The game also uses Liberation Serif and
Liberation Sans at `/usr/share/fonts/truetype/liberation/`.
