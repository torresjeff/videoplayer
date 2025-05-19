#ifndef VIDEODECODING_WINDOW_HPP
#define VIDEODECODING_WINDOW_HPP

#include "UIComponent.hpp"

namespace miniui {

class Window : public UIComponent {
public:
    Window(std::string name);
    ~Window();

    bool Initialize() override;
    void Update(float deltaTime) override;
    void Render() override;
    void Destroy() override;

    size_t Width();
    size_t Height();
private:
    size_t mWidth;
    size_t mHeight;
};

}

#endif //VIDEODECODING_WINDOW_HPP
