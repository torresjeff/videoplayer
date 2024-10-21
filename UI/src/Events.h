#ifndef VIDEODECODING_EVENTS_H
#define VIDEODECODING_EVENTS_H

#include <SDL2/SDL.h>

#include <Decoder/Video.h>

namespace ui {

namespace events {

extern Uint32 EVENT_DRAW_TEXTURE;

}

struct EventDrawTexture {
    SDL_Texture* texture;
    SDL_Rect rect;
    SDL_Renderer* renderer;
    uint8_t* data[MAX_DATA_POINTERS] = {nullptr};
    int lineSize[MAX_DATA_POINTERS];
};

}

#endif //VIDEODECODING_EVENTS_H
