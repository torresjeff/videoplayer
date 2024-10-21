#include <iostream>

#include <SDL2/SDL.h>

#include "UI/App.h"
#include "Events.h"

ui::App::App() {
    int ret = SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER);
    if (ret < 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't initialize SDL: %s", SDL_GetError());
    }
}

ui::App::~App() {
    SDL_Quit();
}

void ui::App::Run() {
    // SDL_Event used to handle events like quit on CTRL + C
    SDL_Event event;
    while (true) {
        // Use this function to poll for currently pending events.
        // Returns 1 if there is a pending event or 0 if there are none
        // available.
        // If event is not NULL, the next event is removed from the queue and
        // stored in the SDL_Event structure pointed to by event.
        SDL_PollEvent(&event);

        // All rendering must occur in the main (UI) thread
        if (event.type == events::EVENT_DRAW_TEXTURE) {
            HandleDrawTexture(event);
        } else if (event.type == SDL_QUIT) {
            std::cout << "Quit event detected. Finishing polling." << std::endl;
            return;
        }
    }
}

void ui::App::HandleDrawTexture(const SDL_Event& event) const {
    EventDrawTexture drawTextureEvent = *((EventDrawTexture*) event.user.data1);

    // TODO: generalize to any pixel format
    SDL_UpdateYUVTexture(
            drawTextureEvent.texture, // the texture to update
            &drawTextureEvent.rect, // a pointer to the rectangle of pixels to update, or NULL to update the entire texture
            drawTextureEvent.data[0], // the raw pixel drawTextureEvent for the Y plane
            drawTextureEvent.lineSize[0], // the number of bytes between rows of pixel drawTextureEvent for the Y plane
            drawTextureEvent.data[1], // the raw pixel drawTextureEvent for the U plane
            drawTextureEvent.lineSize[1], // the number of bytes between rows of pixel drawTextureEvent for the U plane
            drawTextureEvent.data[2], // the raw pixel drawTextureEvent for the V plane
            drawTextureEvent.lineSize[2] // the number of bytes between rows of pixel drawTextureEvent for the V plane
    );

    SDL_RenderClear(drawTextureEvent.renderer);

    SDL_RenderCopy(
            drawTextureEvent.renderer,
            drawTextureEvent.texture,
            nullptr,
            nullptr
    );

    SDL_RenderPresent(drawTextureEvent.renderer);

    // TODO: delete drawTextureEvent?
    delete (EventDrawTexture*)event.user.data1;
}

