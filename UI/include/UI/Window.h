#ifndef VIDEODECODING_WINDOW_H
#define VIDEODECODING_WINDOW_H

#include <string>

#include <SDL2/SDL.h>

class Window {
public:
    Window(std::string title, int width, int height);
    ~Window();

    void Poll();
private:
    std::string mTitle;
    int mWidth;
    int mHeight;

    SDL_Window* mWindow;
    SDL_Renderer* mRenderer;
    SDL_Texture* mTexture;
};

#endif //VIDEODECODING_WINDOW_H
