#ifndef VIDEODECODING_VIDEORENDERER_H
#define VIDEODECODING_VIDEORENDERER_H

#include "Decoder/Video.hpp"

// ivanyeo: You need to do proper composition and encapsulation here if you want to keep your
// ThreadSafeDeque private to the UI library; I'll move it to the public header space for now; Let's discuss.
#include "ThreadSafeDeque.hpp"
#include "UIComponent.hpp"

#include <SDL_rect.h>
#include <SDL_render.h>

namespace miniui {

class Window;

class VideoRenderer : public UIComponent {
public:
    explicit VideoRenderer(Window* window);
    ~VideoRenderer();

    bool Initialize() override;
    void Update(float deltaTime) override;
    void Render() override;
    void Destroy() override;

    /**
     * Launches a worker thread where the scheduling of rendering of video frames is done. I.e. it sleeps
     * until the PTS of the next frame.
     */
    void Start();
    void Stop();

    void QueueVideoSample(VideoSample videoSample);

    bool HandleEvent(const SDL_Event& event) override;

private:
    Window* mWindow;
    ThreadSafeDeque<VideoSample> mVideoSampleBuffer;
    ThreadSafeDeque<VideoSample> mRenderingBuffer;
    std::atomic<bool> mIsRunning = false;

    SDL_Renderer* mRenderer;
    SDL_Texture* mTexture;

    int mCurrentTextureWidth{};
    int mCurrentTextureHeight{};

    uint8_t** pixelData;
    int* lineSize;

private:
    void QueueRender(uint8_t *pixelData[8], int lineSize[8], SDL_Rect rect);
    void PresentFrame();
};

}

#endif //VIDEODECODING_VIDEORENDERER_H
