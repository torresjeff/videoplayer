#ifndef VIDEODECODING_WINDOW_H
#define VIDEODECODING_WINDOW_H

#include <string>

class VideoSample;

class SDL_Window;

namespace ui {
class VideoRenderer;

class Window {
public:
    explicit Window(std::string title);
    ~Window();

    void SetWindowSize(int width, int height);
    void BringToFront();

    int GetWidth() const;
    int GetHeight() const;
    void* GetHandle() const;
private:
    std::string mTitle;

    SDL_Window* mWindow;
};

}

#endif //VIDEODECODING_WINDOW_H
