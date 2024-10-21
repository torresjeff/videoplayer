#ifndef VIDEODECODING_VIDEORENDERER_H
#define VIDEODECODING_VIDEORENDERER_H

#include <chrono>
#include <memory>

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
    bool mIsRunning = false;

    SDL_Renderer* mRenderer;
    SDL_Texture* mTexture;
};

}

#endif //VIDEODECODING_VIDEORENDERER_H
