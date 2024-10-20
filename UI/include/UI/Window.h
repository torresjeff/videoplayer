#ifndef VIDEODECODING_WINDOW_H
#define VIDEODECODING_WINDOW_H

#include <string>

class VideoRenderer;
class VideoSample;

class SDL_Window;

class Window {
public:
    Window(std::string title);
    ~Window();

    void Poll();
    void SetWindowSize(int width, int height);
    void BringToFront();

    bool IsRunning() const;
    int GetWidth() const;
    int GetHeight() const;
    void* GetHandle() const;
private:
    std::string mTitle;
    bool mIsRunning = false;

    SDL_Window* mWindow;
    VideoRenderer* mVideoRenderer;

};

#endif //VIDEODECODING_WINDOW_H
