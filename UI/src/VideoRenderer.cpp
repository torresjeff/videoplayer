
#include "VideoRenderer.hpp"
#include "Window.hpp"
#include "Events.h"

#include <Decoder/Memory.hpp>
#include <Decoder/Video.hpp>
#include <SDL.h>
#include <iostream>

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
    mIsRunning.store(true);

    // Allow buffering of video samples
    SDL_Delay(500);

    auto referencePoint = std::chrono::steady_clock::now();

    while (mIsRunning.load()) {
        auto nextVideoSampleOpt = mVideoSampleBuffer.pop_front();
        if (!nextVideoSampleOpt.has_value()) {
            std::cerr << "[VideoRenderer] Buffer underrun has occurred" << std::endl;
            continue;
        }

        auto nextVideoSample = std::move(nextVideoSampleOpt.value());
        if (nextVideoSample.eof) {
            std::cout << "[VideoRenderer] Received EOF. Stopping renderer." << std::endl;
            Stop();
            return;
        }

        auto framePtsInMillis = (long long)(1000 * nextVideoSample.pts * nextVideoSample.timebase);
        auto elapsed = std::chrono::steady_clock::now() - referencePoint;
        auto elapsedInMillis = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count();
        // TODO: we should leave a little buffer here since the granularity of ticks could be more than 15 ms
        if (elapsedInMillis > framePtsInMillis) {
            std::cerr << "Too late to present frame. Dropping frame! Frame PTS: " << framePtsInMillis << "ms, elapsed: "
                      << elapsedInMillis << "ms" << std::endl;
            continue;
        }

        if (framePtsInMillis > elapsedInMillis) {
            std::cout << "PTS: " << framePtsInMillis << "ms, elapsed: " << elapsedInMillis << "ms, should sleep: " << framePtsInMillis - elapsedInMillis << "ms" << std::endl;
            // If pts is in the future, we have to wait until it's time to present the frame
            // TODO: we should keep in mind that rendering itself will take time, so we should sleep less than the required time
            //  to have a buffer for rendering.
            // ivanyeo: Usually, this doesn't cause a problem becuase the rendering pipeline should be O(1) and so the offsets
            // to go through the display pipeline should be the same. Wondering if you're thinking of something else here; Let's discuss!
            SDL_Delay(framePtsInMillis - elapsedInMillis);
        }

        SDL_Rect rect;
        rect.x = 0;
        rect.y = 0;
        rect.w = mWindow->GetWidth();
        rect.h = mWindow->GetHeight();

        Render(nextVideoSample.data, nextVideoSample.lineSize, rect, std::move(nextVideoSample.image));
    }
}

void ui::VideoRenderer::Stop() {
    mIsRunning.store(false);
}

void ui::VideoRenderer::Render(uint8_t** pixelData, int* lineSize, SDL_Rect rect, AVUniquePtr<uint8_t> image) {
    // Rendering can only be done on the main thread, so queue up the job to render in the main thread
    // TODO: using a unique_ptr would ensure we transfer ownership.
    // ivanyeo: You could, but don't forget that SDL_PushEvent() copies the information into the event queue.
    auto eventDrawTexture = new EventDrawTexture;
    eventDrawTexture->renderer = mRenderer;
    eventDrawTexture->texture = mTexture;
    eventDrawTexture->rect = rect;
    eventDrawTexture->image = std::move(image);
    std::memcpy(eventDrawTexture->data, pixelData, sizeof(eventDrawTexture->data));
    std::memcpy(eventDrawTexture->lineSize, lineSize, sizeof(eventDrawTexture->lineSize));

    SDL_Event event;
    SDL_memset(&event, 0, sizeof(event)); // Clear the event memory
    event.type = events::EVENT_DRAW_TEXTURE;
    event.user.data1 = eventDrawTexture; // Pass the custom data through the event

    // Push the custom event to the event queue
    SDL_PushEvent(&event);
}
