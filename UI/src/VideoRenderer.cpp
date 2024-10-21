#include <iostream>

#include <SDL2/SDL.h>

#include <Decoder/Video.h>

#include "UI/Window.h"
#include "UI/VideoRenderer.h"

ui::VideoRenderer::VideoRenderer(Window* window) : mWindow(window) {
    mRenderer = SDL_CreateRenderer(
            (SDL_Window*)mWindow->GetHandle(),
            -1,
            SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_TARGETTEXTURE
    );

    mTexture = SDL_CreateTexture(
            mRenderer,
            SDL_PIXELFORMAT_YV12,
            SDL_TEXTUREACCESS_STREAMING,
            mWindow->GetWidth(),
            mWindow->GetHeight()
    );
}

ui::VideoRenderer::~VideoRenderer() {
    SDL_DestroyTexture(mTexture);
    SDL_DestroyRenderer(mRenderer);
}

void ui::VideoRenderer::QueueVideoSample(VideoSample videoSample) {
    mVideoSampleBuffer.push_back(videoSample);
}

void ui::VideoRenderer::Start() {
    mIsRunning = true;

    // Allow buffering of video samples
    SDL_Delay(100);

    // Stop when we reach EOF.
    // TODO: signal EOF from decoder
    while (mIsRunning) {
        SDL_Rect rect;
        rect.x = 0;
        rect.y = 0;
        rect.w = mWindow->GetWidth();
        rect.h = mWindow->GetHeight();

        auto nextVideoSample = mVideoSampleBuffer.pop_front();
        if (!nextVideoSample.has_value()) {
            std::cerr << "Buffer underrun has occured" << std::endl;
            continue;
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
}

void ui::VideoRenderer::Stop() {
    mIsRunning = false;
}



