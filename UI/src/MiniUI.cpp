#include "MiniUI/MiniUI.hpp"

#include <chrono>
#include <thread>

namespace miniui {
bool MiniUI::Initialize(int argc, char** argv) {
    int ret = SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER);
    if (ret < 0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Couldn't initialize SDL: %s", SDL_GetError());
        return false;
    }

    SDL_GL_SetSwapInterval(1);

    mUiComponentRegistry = {std::make_unique<UIComponentRegistry>()};
    mIsRunning = {true};
    mLastUpdateTime = {std::chrono::steady_clock::now()};

    this->argc = argc;
    this->argv = argv;

    return true;
}

void MiniUI::Shutdown() {
    mUiComponentRegistry.reset();
    mIsRunning = false;
    SDL_Quit();
}

void MiniUI::Run() {
    while (mIsRunning) {
        ProcessEvents();
    }
}

void MiniUI::ProcessEvents() {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Quit event detected. Finishing polling.");
            mIsRunning = false;
            return;
        }

        mUiComponentRegistry->DispatchEvent(event);
    }
}

UIComponentRegistry& MiniUI::ComponentRegistry() {
    return *mUiComponentRegistry;
}
}
