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

    bool Initialize();
    void Shutdown();
    void Run();
    void Stop() { mIsRunning = false; }

    UIComponentRegistry& ComponentRegistry();
private:
    bool mIsRunning;
    std::chrono::steady_clock::time_point mLastUpdateTime;
    std::unique_ptr<UIComponentRegistry> mUiComponentRegistry;

private:
    void ProcessEvents();
};

}

#endif //VIDEODECODING_MINIUI_HPP
