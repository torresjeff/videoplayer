#ifndef VIDEODECODING_WINDOW_H
#define VIDEODECODING_WINDOW_H

#include <string>

#include "ThreadSafeDeque.h"

class VideoSample;

class SDL_Window;
class SDL_Renderer;
class SDL_Texture;

class Window {
public:
    Window(std::string title, int width, int height);
    ~Window();

    void Poll();
    bool IsRunning() const;
    // TODO: move this to it's own separate Renderer class. Right now it's here for easy testing.
    void QueueVideoSample(VideoSample videoSample);
private:
    std::string mTitle;
    int mWidth;
    int mHeight;
    bool mIsRunning = false;

    SDL_Window* mWindow;
    SDL_Renderer* mRenderer;
    SDL_Texture* mTexture;

    // This is where we buffer any decoded frames we receive from the Decoder, and we pop them when it's time to render the next frame.
    ThreadSafeDeque<VideoSample> mVideoSampleBuffer;
};

#endif //VIDEODECODING_WINDOW_H
