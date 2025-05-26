#ifndef VIDEODECODING_MINIUI_HPP
#define VIDEODECODING_MINIUI_HPP

#include "UIComponentRegistry.hpp"

#include <chrono>
#include <memory>

namespace miniui {

class MiniUI {
public:
    static MiniUI& Instance() {
        static MiniUI instance;
        return instance;
    }

    bool Initialize(int argc, char** argv);
    void Shutdown();
    void Run();
    void Stop() { mIsRunning = false; }

    int Argc() { return argc; }
    char** Argv() { return argv; }

    UIComponentRegistry& ComponentRegistry();
private:
    bool mIsRunning;
    std::chrono::steady_clock::time_point mLastUpdateTime;
    std::unique_ptr<UIComponentRegistry> mUiComponentRegistry;

    int argc;
    char** argv;

private:
//    MiniUI(int argc, char** argv) : mIsRunning{false}, argc{argc}, argv{argv} {}
    void ProcessEvents();
};

}

#endif //VIDEODECODING_MINIUI_HPP
