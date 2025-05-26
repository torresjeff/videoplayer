#ifndef VIDEODECODING_WINDOW_HPP
#define VIDEODECODING_WINDOW_HPP

#include "UIComponent.hpp"

namespace miniui {



class Window : public UIComponent {
public:
    Window();
    ~Window();

    bool Initialize() override = 0;
    void Update(float deltaTime) override = 0;
    void Render() override = 0;
    void Destroy() override = 0;

    void SetSize(int width, int height);
    int Width();
    int Height();
    void SetTitle(const std::string& title);
    void* Handle();

private:
    SDL_Window* mWindow;
};

}

#endif //VIDEODECODING_WINDOW_HPP
