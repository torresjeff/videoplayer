#ifndef VIDEODECODING_VIDEORENDERER_H
#define VIDEODECODING_VIDEORENDERER_H

#include "Decoder/Video.hpp"

// ivanyeo: You need to do proper composition and encapsulation here if you want to keep your
// ThreadSafeDeque private to the UI library; I'll move it to the public header space for now; Let's discuss.
#include "ThreadSafeDeque.hpp"

#include <SDL_rect.h>
#include <SDL_render.h>

namespace miniui {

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

    void Render(uint8_t *pixelData[8], int lineSize[8], SDL_Rect rect);
};

}

#endif //VIDEODECODING_VIDEORENDERER_H
