#include "columns/columns.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <stdexcept>
#include <string>

namespace columns {
static std::string create_log_SDL(const std::string& preamble) {
    return preamble + " error: " + SDL_GetError();
}

void init_graphics() {
    if (not SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS)) {
        throw std::runtime_error(create_log_SDL("SDL_Init"));
    }

    if (not TTF_Init()) {
        const auto error = create_log_SDL("TTF_Init");
        SDL_Quit();
        throw std::runtime_error(error);
    }
}

void stop_graphics() {
    TTF_Quit();
    SDL_Quit();
}
} // namespace columns
