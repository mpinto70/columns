#include "WindowSDL.h"

#include <SDL3_ttf/SDL_ttf.h>

#include <stdexcept>

namespace graphics {

WindowSDL::WindowSDL(
      const std::string& name,
      int left,
      int top,
      int width,
      int height,
      const ColorTripletT& color)
      : window_(nullptr),
        renderer_(nullptr),
        color_(color) {
    window_ = SDL_CreateWindow(name.c_str(), width, height, 0);
    if (window_ == nullptr) {
        throw std::runtime_error(
              "WindowSDL - error creating window: " + std::string(SDL_GetError()));
    }
    SDL_SetWindowPosition(window_, left, top);
    renderer_ = SDL_CreateRenderer(window_, nullptr);
    if (renderer_ == nullptr) {
        const std::string error = SDL_GetError();
        SDL_DestroyWindow(window_);
        throw std::runtime_error("WindowSDL - error creating renderer: " + error);
    }
    SDL_SetRenderVSync(renderer_, 1);
}

WindowSDL::~WindowSDL() {
    SDL_DestroyRenderer(renderer_);
    SDL_DestroyWindow(window_);
}

void WindowSDL::clear() {
    if (not SDL_SetRenderDrawColor(renderer_, color_[0], color_[1], color_[2], SDL_ALPHA_OPAQUE)) {
        throw std::runtime_error("WindowSDL::clear - SDL_SetRenderDrawColor error");
    }
    if (not SDL_RenderClear(renderer_)) {
        throw std::runtime_error("WindowSDL::clear - SDL_RenderClear error");
    }
}

void WindowSDL::update() {
    SDL_RenderPresent(renderer_);
}

void WindowSDL::line(int x1, int y1, int x2, int y2, const ColorTripletT& sdl_color) {
    if (not SDL_SetRenderDrawColor(
              renderer_,
              sdl_color[0],
              sdl_color[1],
              sdl_color[2],
              SDL_ALPHA_OPAQUE)) {
        throw std::runtime_error("WindowSDL::line - error no SDL_SetRenderDrawColor");
    }

    if (not SDL_RenderLine(renderer_, x1, y1, x2, y2)) {
        throw std::runtime_error("WindowSDL::line - SDL_RenderLine error");
    }
}

void WindowSDL::rectangle(const SDL_Rect& rect, const ColorTripletT& color) {
    if (not SDL_SetRenderDrawColor(renderer_, color[0], color[1], color[2], SDL_ALPHA_OPAQUE)) {
        throw std::runtime_error("WindowSDL::rectangle - error no SDL_SetRenderDrawColor");
    }
    SDL_FRect render_rect;
    SDL_RectToFRect(&rect, &render_rect);
    if (not SDL_RenderRect(renderer_, &render_rect)) {
        throw std::runtime_error("WindowSDL::rectangle - SDL_RenderRect error");
    }
}

void WindowSDL::fill(const SDL_Rect& rect, const ColorTripletT& color) {
    if (not SDL_SetRenderDrawColor(renderer_, color[0], color[1], color[2], SDL_ALPHA_OPAQUE)) {
        throw std::runtime_error("WindowSDL::fill - error no SDL_SetRenderDrawColor");
    }
    SDL_FRect render_rect;
    SDL_RectToFRect(&rect, &render_rect);
    if (not SDL_RenderFillRect(renderer_, &render_rect)) {
        throw std::runtime_error("WindowSDL::fill - error no SDL_RenderFillRect");
    }
}

SDL_Rect WindowSDL::write(
      const std::string& text,
      int x,
      int y,
      const std::string& font_name,
      int font_size,
      const ColorTripletT& color) {
    TTF_Font* font = nullptr;
    SDL_Surface* surface = nullptr;
    SDL_Texture* texture = nullptr;
    try {
        const SDL_Color sdl_color = { color[0], color[1], color[2], SDL_ALPHA_OPAQUE };

        font = TTF_OpenFont(font_name.c_str(), font_size);
        if (font == nullptr) {
            throw std::runtime_error("WindowSDL::write - opening font " + font_name);
        }

        surface = TTF_RenderText_Blended(font, text.c_str(), text.size(), sdl_color);
        if (surface == nullptr) {
            throw std::runtime_error("WindowSDL::write - getting the surface " + text);
        }

        texture = SDL_CreateTextureFromSurface(renderer_, surface);
        if (texture == nullptr) {
            throw std::runtime_error("WindowSDL::write - getting the texture");
        }

        const SDL_Rect dst = { x, y, surface->w, surface->h };
        SDL_FRect render_dst;
        SDL_RectToFRect(&dst, &render_dst);
        if (not SDL_RenderTexture(renderer_, texture, nullptr, &render_dst)) {
            throw std::runtime_error("WindowSDL::write - SDL_RenderTexture error");
        }
        SDL_DestroySurface(surface);
        TTF_CloseFont(font);
        SDL_DestroyTexture(texture);
        return dst;
    } catch (...) {
        // Clean up the surface and font
        if (surface != nullptr) {
            SDL_DestroySurface(surface);
        }
        if (font != nullptr) {
            TTF_CloseFont(font);
        }
        if (texture != nullptr) {
            SDL_DestroyTexture(texture);
        }
        throw;
    }
}
} // namespace graphics
