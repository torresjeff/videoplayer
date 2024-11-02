#include "UI/Events.h"

// ivanyeo: You need to register the event here and check for the error, e.g.
//
//    MY_CUSTOM_EVENT = SDL_RegisterEvents(1);
//    if (MY_CUSTOM_EVENT == (Uint32)-1) {
//        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't register custom event: %s", SDL_GetError());
//        SDL_Quit();
//        return -1;
//    }
//
namespace ui::events {
    Uint32 EVENT_DRAW_TEXTURE = SDL_RegisterEvents(1);
}
