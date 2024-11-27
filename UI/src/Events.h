#ifndef VIDEODECODING_EVENTS_H
#define VIDEODECODING_EVENTS_H

#include "Decoder/Video.hpp"

#include <SDL.h>

namespace ui::events {
    extern Uint32 EVENT_DRAW_TEXTURE;
}

namespace ui {
    struct EventDrawTexture {
        SDL_Texture* texture {};
        SDL_Rect rect {};
        AVUniquePtr<uint8_t> image{nullptr};
        SDL_Renderer* renderer {};
        uint8_t* data[MAX_DATA_POINTERS] {};
        int lineSize[MAX_DATA_POINTERS] {};
    };

}

#endif // VIDEODECODING_EVENTS_H
