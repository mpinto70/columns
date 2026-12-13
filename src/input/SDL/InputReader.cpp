#include "InputReader.h"

#include <SDL3/SDL.h>

namespace input {
namespace sdl {
game::Messages::List InputReader::read_input_() {
    game::Messages::List res;
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        // If user closes the window
        if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
            res.push_back(game::EMessage::Stop);
            return res;
        }
        // If user presses any key
        if (event.type == SDL_EVENT_KEY_DOWN) {
            switch (event.key.key) {
                case SDLK_LEFT:
                    res.push_back(game::EMessage::MoveLeft);
                    break;
                case SDLK_RIGHT:
                    res.push_back(game::EMessage::MoveRight);
                    break;
                case SDLK_UP:
                    res.push_back(game::EMessage::RollUp);
                    break;
                case SDLK_DOWN:
                    res.push_back(game::EMessage::RollDown);
                    break;
                case SDLK_SPACE:
                    res.push_back(game::EMessage::DropDown);
                    break;
                case SDLK_ESCAPE:
                    res.push_back(game::EMessage::Stop);
                    return res;
                default:
                    break;
            }
        }
    }
    return res;
}
} // namespace sdl
} // namespace input
