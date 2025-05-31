#ifndef VIDEODECODING_EVENTS_H
#define VIDEODECODING_EVENTS_H

#include <SDL.h>

#include <string>


namespace miniui {

extern Uint32 EVENT_DRAW_TEXTURE;

struct EventDrawTexture {
    std::string rendererId;
};
}

#endif // VIDEODECODING_EVENTS_H
