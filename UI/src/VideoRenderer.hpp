#ifndef VIDEODECODING_VIDEORENDERER_H
#define VIDEODECODING_VIDEORENDERER_H

#include "VideoPlayerApp.hpp"
#include "ThreadSafeDeque.hpp"

#include <SDL_rect.h>
#include <SDL_render.h>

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
    ThreadSafeDeque<VideoSample> mVideoSampleBuffer;
    std::atomic<bool> mIsRunning = false;

    SDL_Renderer* mRenderer;
    SDL_Texture* mTexture;

    void Render(uint8_t* pixelData[8], int lineSize[8], SDL_Rect rect, AVUniquePtr<uint8_t> image);
};

}

#endif //VIDEODECODING_VIDEORENDERER_H
