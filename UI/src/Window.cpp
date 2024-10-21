#include <iostream>
#include <utility>

#include <SDL2/SDL.h>

#include "UI/Window.h"

ui::Window::Window(std::string title) : mTitle(std::move(title)) {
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
}

ui::Window::~Window() {
    SDL_DestroyWindow(mWindow);
}

void* ui::Window::GetHandle() const {
    return mWindow;
}

int ui::Window::GetWidth() const {
    int w, h;
    SDL_GetWindowSize(mWindow, &w, &h);
    return w;
}

int ui::Window::GetHeight() const {
    int w, h;
    SDL_GetWindowSize(mWindow, &w, &h);
    return h;
}

void ui::Window::SetWindowSize(int width, int height) {
    SDL_SetWindowSize(mWindow, width, height);
}

void ui::Window::BringToFront() {
    SDL_RaiseWindow(mWindow);
}
