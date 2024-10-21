#include <iostream>

#include <SDL2/SDL.h>

#include <Decoder/Video.h>

#include "UI/Window.h"
#include "UI/VideoRenderer.h"
#include "Events.h"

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
    mVideoSampleBuffer.push_back(std::move(videoSample));
}

void ui::VideoRenderer::Start() {
    mIsRunning = true;

    // Allow buffering of video samples
    SDL_Delay(200);

    // Stop when we reach EOF.
    // TODO: signal EOF from decoder
    while (mIsRunning) {
        auto nextVideoSampleOpt = mVideoSampleBuffer.pop_front();
        if (!nextVideoSampleOpt.has_value()) {
//            std::cerr << "Buffer underrun has occured" << std::endl;
            continue;
        }

        auto nextVideoSample = nextVideoSampleOpt.value();
        if (nextVideoSample.eof) {
            std::cout << "[VideoRenderer] Received EOF. Stopping renderer." << std::endl;
            Stop();
            return;
        }


        // TODO: check PTS and sleep for the appropriate time until we have to show the frame.
        //  For now, use a fixed value of 1/30 (30 fps).

        auto beforeDelay = std::chrono::steady_clock::now();
        SDL_Delay(1000 * 1/60); // fixed 30 fps for now
        auto afterDelay = std::chrono::steady_clock::now();

        std::cout << "Slept for " << std::chrono::duration_cast<std::chrono::milliseconds>(afterDelay - beforeDelay).count() << "ms" << std::endl;

        SDL_Rect rect;
        rect.x = 0;
        rect.y = 0;
        rect.w = mWindow->GetWidth();
        rect.h = mWindow->GetHeight();


        Render(nextVideoSample.data, nextVideoSample.lineSize, rect);
    }
}

void ui::VideoRenderer::Stop() {
    mIsRunning = false;
}

void ui::VideoRenderer::Render(uint8_t** pixelData, int* lineSize, SDL_Rect rect) {
    // Rendering can only be done on the main thread, so queue up the job to render in the main thread
    auto* eventDrawTexture = new EventDrawTexture;
    eventDrawTexture->renderer = mRenderer;
    eventDrawTexture->texture = mTexture;
    eventDrawTexture->rect = rect;
    std::memcpy(eventDrawTexture->data, pixelData, sizeof(eventDrawTexture->data));
    std::memcpy(eventDrawTexture->lineSize, lineSize, sizeof(eventDrawTexture->lineSize));

    SDL_Event event;
    SDL_memset(&event, 0, sizeof(event)); // Clear the event memory
    event.type = events::EVENT_DRAW_TEXTURE;
    event.user.data1 = eventDrawTexture; // Pass the custom data through the event

    // Push the custom event to the event queue
    SDL_PushEvent(&event);

    // TODO: should this be deleted after rendering instead?
//    delete eventDrawTexture;
}



