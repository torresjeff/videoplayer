#include <iostream>
#include <utility>

#include <SDL2/SDL.h>

#include <Decoder/Video.h>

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
            width, // TODO: what happens with the video resolution? We won't know the resolution until we've loaded the codec context
            height,
            SDL_WINDOW_OPENGL | SDL_WINDOW_ALLOW_HIGHDPI
    );
    SDL_GL_SetSwapInterval(1);

    mRenderer = SDL_CreateRenderer(
            mWindow,
            -1,
            SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_TARGETTEXTURE
    );

    mTexture = SDL_CreateTexture(
            mRenderer,
            SDL_PIXELFORMAT_YV12,
            SDL_TEXTUREACCESS_STREAMING,
            width, // TODO: what happens with the video resolution?
            height
    );

    mIsRunning = true;
}

Window::~Window() {
    SDL_DestroyRenderer(mRenderer);
    SDL_DestroyWindow(mWindow);
    SDL_Quit();
}

void Window::Poll() {
    SDL_Delay(100);

    // SDL_Event used to handle quit event on Ctrl + C
    SDL_Event event;

    // Use this function to poll for currently pending events.
    // Returns 1 if there is a pending event or 0 if there are none
    // available.
    // If event is not NULL, the next event is removed from the queue and
    // stored in the SDL_Event structure pointed to by event.
    SDL_PollEvent(&event);

    if (event.type == SDL_QUIT)
    {
        std::cout << "Quit event detected. Finishing polling." << std::endl;
        mIsRunning = false;
        return;
    }

    SDL_Rect rect;
    rect.x = 0;
    rect.y = 0;
    rect.w = mWidth; // TODO: what happens with the video resolution? This may be different from the Window resolution
    rect.h = mHeight;

    auto nextVideoSample = mVideoSampleBuffer.pop_front();
    if (!nextVideoSample.has_value()) {
        return;
    }

    SDL_UpdateYUVTexture(
            mTexture, // the texture to update
            &rect, // a pointer to the rectangle of pixels to update, or NULL to update the entire texture
            nextVideoSample.value().data[0], // the raw pixel data for the Y plane
            nextVideoSample.value().lineSize[0], // the number of bytes between rows of pixel data for the Y plane
            nextVideoSample.value().data[1], // the raw pixel data for the U plane
            nextVideoSample.value().lineSize[1], // the number of bytes between rows of pixel data for the U plane
            nextVideoSample.value().data[2], // the raw pixel data for the V plane
            nextVideoSample.value().lineSize[2] // the number of bytes between rows of pixel data for the V plane
            );

    SDL_RenderClear(mRenderer);

    SDL_RenderCopy(
            mRenderer,
            mTexture,
            nullptr,
            nullptr
            );

    SDL_RenderPresent(mRenderer);
}

bool Window::IsRunning() const {
    return mIsRunning;
}

void Window::QueueVideoSample(VideoSample videoSample) {
    mVideoSampleBuffer.push_back(videoSample);
}
