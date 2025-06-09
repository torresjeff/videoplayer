#include "MiniUI/VideoRenderer.hpp"
#include "MiniUI/Window.hpp"
#include "MiniUI/Events.h"

#include <Decoder/Video.hpp>

#include <SDL.h>

#include <iostream>
#include <thread>

#define AV_SYNC_THRESHOLD_MS 16
#define FRAME_DROP_THRESHOLD_MS 50

miniui::VideoRenderer::VideoRenderer(Window* window) : mWindow(window), mTexture(nullptr) {
    mRenderer = SDL_CreateRenderer(
        (SDL_Window*) mWindow->Handle(),
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_TARGETTEXTURE
    );
}

miniui::VideoRenderer::VideoRenderer(Window* window, MediaSynchronizer* mediaSynchronizer) :
        mWindow(window), mMediaSynchronizer(mediaSynchronizer), mTexture(nullptr) {
    mRenderer = SDL_CreateRenderer(
        (SDL_Window*) mWindow->Handle(),
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC | SDL_RENDERER_TARGETTEXTURE
    );
}

miniui::VideoRenderer::~VideoRenderer() {
    if (mTexture != nullptr) {
        SDL_DestroyTexture(mTexture);
    }
    SDL_DestroyRenderer(mRenderer);
}

void miniui::VideoRenderer::QueueVideoSample(VideoSample&& videoSample) {
    mVideoSampleBuffer.push_back(std::move(videoSample));
}

void miniui::VideoRenderer::Start() {
    mIsRunning.store(true);

    std::thread t{
        [this] {
            while (mIsRunning.load()) {
                auto nextVideoSample = mVideoSampleBuffer.pop_front();

                if (nextVideoSample.eof) {
                    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Received EOF. Stopping VideoRenderer.");
                    Stop();
                    return;
                }


                if (nextVideoSample.width != mCurrentTextureWidth || nextVideoSample.height != mCurrentTextureHeight) {
                    if (!mTexture) {
                        mTexture = SDL_CreateTexture(
                            mRenderer,
                            SDL_PIXELFORMAT_YV12,
                            SDL_TEXTUREACCESS_STREAMING,
                            nextVideoSample.width,
                            nextVideoSample.height
                        );
                    }

                    mCurrentTextureWidth = nextVideoSample.width;
                    mCurrentTextureHeight = nextVideoSample.height;
                }

                long long referencePointMs{};
                if (mMediaSynchronizer) {
                    referencePointMs = mMediaSynchronizer->GetCurrentTimeMs();
                } else {
                    // TODO: fix the path with no media synchronizer
                    referencePointMs = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();
                }

                auto framePtsInMillis = (long long) (1000 * nextVideoSample.pts * nextVideoSample.timebase);
                // If ptsDiff > 0, frame arrived early, we're going to need to sleep so that we can present it.
                // If ptsDiff == 0, frame is in perfect sync with the reference point (in this implementation, the reference point is the audio pts).
                // If ptsDiff < 0, frame arrived late, we can either drop it (if it's too late) or we can choose to present it immediately
                //    if it's withinin an acceptable threshold
                auto ptsDiffMs = framePtsInMillis - referencePointMs;

                if (ptsDiffMs < -AV_SYNC_THRESHOLD_MS) {
                    // The video is way behind, drop the frame!
                    SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "Too late to present frame. Dropping frame! Frame PTS %lld ms"
                        ", reference clock: %lld ms, pts diff: %lld ms", framePtsInMillis, referencePointMs, ptsDiffMs);
                    continue;
                }
                if (ptsDiffMs > AV_SYNC_THRESHOLD_MS) {
                    // The video is early, sleep until it's time to present the frame.
                    // TODO: replace SDL_Delay with SDL_AddTimer so we can simply fire and forget without blocking this thread by sleeping?
                    //    We would have to call QueueRender once the timer is triggered
                    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Frame arrived early. Frame PTS: %lld, referenceClock (last audio PTS in ms): %lld"
                        ", sleeping for (ptsDiff): %lld", framePtsInMillis, referencePointMs, ptsDiffMs);
                    SDL_Delay(ptsDiffMs);
                }

                // If we're here, we have either slept enough so that we can render the frame, or this frame is within
                // an acceptable AV sync threshold (so we just render it immediately).
                QueueRender(std::move(nextVideoSample));
            }
        }
    };
    // TODO: detaching means we can no longer join on this thread. How will we know when the renderer has finished?
    //  Should we instead return the thread handle so that the user can join on the thread if they wish to do so?
    t.detach();
}

void miniui::VideoRenderer::Stop() {
    mIsRunning.store(false);
}

void miniui::VideoRenderer::QueueRender(VideoSample&& videoSample) {
    // Rendering can only be done on the main thread, so queue up the request to render in the main thread
    auto* eventDrawTexture = new EventDrawTexture{};
    eventDrawTexture->rendererId = mId;


    this->nextVideoSample = std::move(videoSample);

    // We can not directly render here because this method doesn't run in the main thread,
    // so we just signal the main thread that we're ready to render and wait until we receive
    // the event and handle it from the main thread (see HandleEvent method).
    SDL_Event event;
    SDL_memset(&event, 0, sizeof(event)); // Clear the event memory
    event.type = EVENT_DRAW_TEXTURE;
    event.user.data1 = eventDrawTexture;
    event.user.data2 = nullptr;

    // Push the custom event to the event queue
    // From the SDL docs: "This function is thread-safe, and can be called from other threads safely."
    SDL_PushEvent(&event);
}

bool miniui::VideoRenderer::HandleEvent(const SDL_Event& event) {
    if (event.type == EVENT_DRAW_TEXTURE) {
        auto* drawTextureEvent = static_cast<EventDrawTexture*>(event.user.data1);
        if (drawTextureEvent->rendererId == mId) {
            PresentFrame();
            delete drawTextureEvent;
            return true;
        }
    }
    return false;
}

void miniui::VideoRenderer::PresentFrame() {
    int windowWidth, windowHeight;
    SDL_GetRendererOutputSize(mRenderer, &windowWidth, &windowHeight);

    float windowAspectRatio = (float) windowWidth / (float) windowHeight;
    float textureAspectRatio = (float) mCurrentTextureWidth / (float) mCurrentTextureHeight;

    SDL_Rect destinationRect;
    // Apply letterboxing/pillarboxing depending on aspect ratio
    if (textureAspectRatio > windowAspectRatio) {
        // Video is wider than window
        destinationRect.w = windowWidth;
        destinationRect.h = windowWidth / textureAspectRatio;
        destinationRect.x = 0;
        destinationRect.y = (windowHeight - destinationRect.h) / 2;
    } else {
        // Video is taller than window
        destinationRect.w = windowHeight * textureAspectRatio;
        destinationRect.h = windowHeight;
        destinationRect.x = (windowWidth - destinationRect.w) / 2;
        destinationRect.y = 0;
    }


    // All of these functions must be called from the main thread
    // TODO: lock pixelData/lineSize so that the worker thread cannot change its values while the main thread
    //  uses them for rendering.
    SDL_UpdateYUVTexture(
        mTexture, // the texture to update
        nullptr, // a pointer to the rectangle of pixels to update, or NULL to update the entire texture
        nextVideoSample.data[0], // the raw pixel drawTextureEvent for the Y plane
        nextVideoSample.lineSize[0], // the number of bytes between rows of pixel drawTextureEvent for the Y plane
        nextVideoSample.data[1], // the raw pixel drawTextureEvent for the U plane
        nextVideoSample.lineSize[1], // the number of bytes between rows of pixel drawTextureEvent for the U plane
        nextVideoSample.data[2], // the raw pixel drawTextureEvent for the V plane
        nextVideoSample.lineSize[2] // the number of bytes between rows of pixel drawTextureEvent for the V plane
    );

    SDL_RenderClear(mRenderer);


    SDL_RenderCopy(
        mRenderer,
        mTexture,
        nullptr,
        &destinationRect
    );

    SDL_RenderPresent(mRenderer);
}

bool miniui::VideoRenderer::Initialize() {
    return true;
}

void miniui::VideoRenderer::Destroy() {
}
