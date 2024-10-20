#ifndef VIDEODECODING_VIDEORENDERER_H
#define VIDEODECODING_VIDEORENDERER_H

#include <memory>

#include "ThreadSafeDeque.h"

class VideoSample;
class Window;

class SDL_Renderer;
class SDL_Texture;

class VideoRenderer {
public:
    explicit VideoRenderer(Window* window);
    ~VideoRenderer();

    void Start();
    void Stop();
    void QueueVideoSample(VideoSample videoSample);
private:
    Window* mWindow;
    SDL_Renderer* mRenderer;
    SDL_Texture* mTexture;
    // This is where we buffer any decoded frames we receive from the Decoder, and we pop them when it's time to render the next frame.
    ThreadSafeDeque<VideoSample> mVideoSampleBuffer;

    bool mIsRunning = false;
};

#endif //VIDEODECODING_VIDEORENDERER_H
