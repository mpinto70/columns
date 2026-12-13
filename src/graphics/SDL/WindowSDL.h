#pragma once

#include <SDL3/SDL.h>

#include <array>
#include <string>

namespace graphics {

using ColorTripletT = std::array<Uint8, 3>;

class WindowSDL {
public:
    WindowSDL(
          const std::string& name,
          int left,
          int top,
          int width,
          int height,
          const ColorTripletT& color);
    ~WindowSDL();

    WindowSDL(const WindowSDL&) = delete;
    WindowSDL& operator=(const WindowSDL&) = delete;
    WindowSDL(WindowSDL&&) = delete;
    WindowSDL& operator=(WindowSDL&&) = delete;

    void clear();

    void update();

    void line(int x1, int y1, int x2, int y2, const ColorTripletT& color);

    void rectangle(const SDL_Rect& rect, const ColorTripletT& color);

    void fill(const SDL_Rect& rect, const ColorTripletT& color);

    SDL_Rect write(
          const std::string& text,
          int x,
          int y,
          const std::string& font_name,
          int font_size,
          const ColorTripletT& color);

private:
    SDL_Window* window_;
    SDL_Renderer* renderer_;
    ColorTripletT color_;
};
} // namespace graphics
