#include <iostream>
#include <utility>

#include <SDL2/SDL.h>

#include "UI/Window.h"

Window::Window(std::string title) : mTitle(std::move(title)) {
    int ret = SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER);
    if (ret < 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't initialize SDL: %s", SDL_GetError());

    }

    // Skip error checking for easier readability

    mWindow = SDL_CreateWindow(
            title.c_str(),
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_CENTERED,
            SDL_WINDOWPOS_UNDEFINED,
            SDL_WINDOWPOS_UNDEFINED,
            SDL_WINDOW_OPENGL | SDL_WINDOW_ALLOW_HIGHDPI | SDL_WINDOW_RESIZABLE
    );
    SDL_GL_SetSwapInterval(1);

    mIsRunning = true;
}

Window::~Window() {
    SDL_DestroyWindow(mWindow);
    SDL_Quit();
}

void Window::Poll() {
    SDL_Delay(1000 * 1/60); // 30fps

    // SDL_Event used to handle quit event on Ctrl + C
    SDL_Event event;

    // Use this function to poll for currently pending events.
    // Returns 1 if there is a pending event or 0 if there are none
    // available.
    // If event is not NULL, the next event is removed from the queue and
    // stored in the SDL_Event structure pointed to by event.
    SDL_PollEvent(&event);

    if (event.type == SDL_QUIT)
    {
        std::cout << "Quit event detected. Finishing polling." << std::endl;
        mIsRunning = false;
        return;
    }
}

bool Window::IsRunning() const {
    return mIsRunning;
}

void* Window::GetHandle() const {
    return mWindow;
}

int Window::GetWidth() const {
    int w, h;
    SDL_GetWindowSize(mWindow, &w, &h);
    return w;
}

int Window::GetHeight() const {
    int w, h;
    SDL_GetWindowSize(mWindow, &w, &h);
    return h;
}

void Window::SetWindowSize(int width, int height) {
    SDL_SetWindowSize(mWindow, width, height);
}

void Window::BringToFront() {
    SDL_RaiseWindow(mWindow);
}
