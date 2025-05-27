#include "MiniUI/Window.hpp"

namespace miniui {

Window::Window() {
    // TODO: should this be initialized in the constructor or in the Initialize() method?
    //  I think it should be in Initialize() because from the constructor our "framework" is still
    //  not aware of the existence of the new window. Plus, what if a window is instantiated but never used?
    //  Or there was some error initializing? Now we have a window that is not being managed by the registry.
    mWindow = SDL_CreateWindow(
        "",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOW_OPENGL | SDL_WINDOW_ALLOW_HIGHDPI | SDL_WINDOW_RESIZABLE
    );

}

Window::~Window() {
    SDL_LogDebug(SDL_LOG_CATEGORY_APPLICATION, "Window destructor invoked.");
    SDL_DestroyWindow(mWindow);
}

void Window::SetSize(int width, int height) {
    SDL_SetWindowSize(mWindow, width, height);
}

int Window::Width() {
    int w;
    SDL_GetWindowSize(mWindow, &w, nullptr);
    return w;

}

int Window::Height() {
    int h;
    SDL_GetWindowSize(mWindow, nullptr, &h);
    return h;
}

void Window::SetTitle(const std::string& title) {
    SDL_SetWindowTitle(mWindow, title.c_str());
}

void* Window::Handle() {
    return mWindow;
}


}