#ifndef VIDEODECODING_VIDEORENDERER_H
#define VIDEODECODING_VIDEORENDERER_H

#include <atomic>
#include <chrono>
#include <memory>

#include <SDL_rect.h>

#include "../../src/ThreadSafeDeque.h"

class VideoSample;

class SDL_Renderer;
class SDL_Texture;

namespace ui {

class Window;

class VideoRenderer {
public:
    explicit VideoRenderer(Window* window);
    ~VideoRenderer();

    void Start();
    void Stop();
    void QueueVideoSample(VideoSample videoSample);
private:
    Window* mWindow;
    // This is where we buffer any decoded frames we receive from the Decoder, and we pop them when it's time to render the next frame.
    ThreadSafeDeque<VideoSample> mVideoSampleBuffer;
    std::atomic<bool> mIsRunning = false;

    SDL_Renderer* mRenderer;
    SDL_Texture* mTexture;

    void Render(uint8_t *pixelData[8], int lineSize[8], SDL_Rect rect);
};

}

#endif //VIDEODECODING_VIDEORENDERER_H
