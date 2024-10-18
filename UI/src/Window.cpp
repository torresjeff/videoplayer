#include <iostream>
#include <utility>

#include "UI/Window.h"

Window::Window(std::string title, int width, int height) : mTitle(std::move(title)), mWidth(width), mHeight(height) {
    int ret = SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER);
    if (ret < 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't initialize SDL: %s", SDL_GetError());

    }

    // Skip error checking for easier readability

    mWindow = SDL_CreateWindow(
            title.c_str(),
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            width,
            height,
            SDL_WINDOW_OPENGL | SDL_WINDOW_ALLOW_HIGHDPI
    );

    mRenderer = SDL_CreateRenderer(
            mWindow,
            -1,
            SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_TARGETTEXTURE
    );

    mTexture = SDL_CreateTexture(
            mRenderer,
            SDL_PIXELFORMAT_YV12,
            SDL_TEXTUREACCESS_STREAMING,
            width,
            height
    );


}

Window::~Window() {
    SDL_DestroyRenderer(mRenderer);
    SDL_DestroyWindow(mWindow);
    SDL_Quit();
}

void Window::Poll() {
    // SDL_Event used to handle quit event on Ctrl + C
    SDL_Event event;
    SDL_Rect r;

    while (true)
    {
        // Use this function to poll for currently pending events.
        // Returns 1 if there is a pending event or 0 if there are none
        // available.
        // If event is not NULL, the next event is removed from the queue and
        // stored in the SDL_Event structure pointed to by event.
        SDL_PollEvent(&event);

        if (event.type == SDL_QUIT)
        {
            break;
        }

        r.x = rand()%1000;
        r.y = rand()%1000;

        // Use this function to set a texture as the current rendering target.
        // Returns 0 on success or a negative error code on failure; call
        // SDL_GetError() for more information.
        SDL_SetRenderTarget(
                mRenderer,   // the rendering context
                mTexture     // the targeted texture, which must be created with
                // the SDL_TEXTUREACCESS_TARGET flag, or NULL for
                // the default render target
        );

        // Use this function to set the color used for drawing operations
        // (Rect, Line and Clear).
        // See -> SDL_RenderClear()
        // rgb(0, 0, 0) = black
        SDL_SetRenderDrawColor(
                mRenderer,   // the rendering context
                0x00,       // r, the red value used to draw on the rendering target
                0x00,       // g, the green value used to draw on the rendering target
                0x00,       // b, the blue value used to draw on the rendering target
                0x00        // a, the alpha value used to draw on the rendering target;
                // usually SDL_ALPHA_OPAQUE (255). Use
                // SDL_SetRenderDrawBlendMode to specify how the
                // alpha channel is used
        );

        // Use this function to clear the current rendering target with the
        // drawing color.
        SDL_RenderClear(mRenderer);

        // Use this function to draw a rectangle on the current rendering target.
        SDL_RenderDrawRect(
                mRenderer,   // the rendering context
                &r          // an SDL_Rect structure representing the rectangle
                // to draw, or NULL to outline the entire rendering target
        );

        SDL_SetRenderDrawColor(
                mRenderer,
                0xFF,
                0x00,
                0x00,
                0x00
        );

        // Use this function to fill a rectangle on the current rendering target
        // with the drawing color.
        SDL_RenderFillRect(
                mRenderer,   // the rendering context
                &r          // the SDL_Rect structure representing the rectangle
                // to fill, or NULL for the entire rendering target
        );

        SDL_SetRenderTarget(mRenderer, NULL);

        // Use this function to copy a portion of the texture to the current
        // rendering target.
        SDL_RenderCopy(
                mRenderer,
                mTexture,
                NULL,
                NULL
        );

        // Use this function to update the screen with any rendering performed
        // since the previous call.
        SDL_RenderPresent(mRenderer);    // [2]

        // allow for cpu scheduling
        SDL_Delay(100);
    }
}
