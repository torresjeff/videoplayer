#ifndef VIDEODECODING_MINIUI_HPP
#define VIDEODECODING_MINIUI_HPP

#include "UIComponentRegistry.hpp"

#include <memory>

class MiniUI {
public:
    static MiniUI& GetInstance() {
        static MiniUI instance;
        return instance;
    }

    bool Initialize();
    void Shutdown();
    void Run();
    void Stop() { mIsRunning = false; }
private:
    bool mIsRunning;
    std::unique_ptr<UIComponentRegistry> mComponentRegistry;
};

#endif //VIDEODECODING_MINIUI_HPP
