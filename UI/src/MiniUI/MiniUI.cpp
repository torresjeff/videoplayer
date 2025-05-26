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
    const int TARGET_FPS{60};
    const std::chrono::milliseconds TARGET_FRAME_DURATION{1000 / TARGET_FPS};

    while (mIsRunning) {
        auto frameStart = std::chrono::steady_clock::now();

        auto deltaTime = std::chrono::duration<float>{frameStart - mLastUpdateTime}.count();
        mLastUpdateTime = frameStart;

        ProcessEvents();
        mUiComponentRegistry->UpdateAll(deltaTime);
        mUiComponentRegistry->RenderAll();


        auto frameEnd{std::chrono::steady_clock::now()};
        auto frameDuration{frameEnd - frameStart};
        if (frameDuration < TARGET_FRAME_DURATION) {
            std::this_thread::sleep_for(TARGET_FRAME_DURATION - frameDuration);
        }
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


        if (event.type == SDL_USEREVENT) {
        SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Dispatching user event");
        }
        mUiComponentRegistry->DispatchEvent(event);
    }
}

UIComponentRegistry& MiniUI::ComponentRegistry() {
    return *mUiComponentRegistry;
}
}
