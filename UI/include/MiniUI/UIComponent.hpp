#ifndef VIDEODECODING_UICOMPONENT_HPP
#define VIDEODECODING_UICOMPONENT_HPP

#include <SDL.h>

#include <string>

namespace miniui {

class UIComponent {
public:
    UIComponent(std::string id);
    virtual ~UIComponent();

    // Lifecycle methods
    virtual bool Initialize() = 0;
    virtual void Update(float deltaTime) = 0;
    virtual void Render() = 0;
    virtual void Destroy() = 0;

    // TODO: do not leak the SDL_Event type. We have to do some sort of translation from SDL_Events to our own type
    virtual bool HandleEvent(const SDL_Event& event);

    std::string Id() const;
    std::string IsInitialized() const;
private:
    std::string mId;
    bool mInitialized;
};

}


#endif //VIDEODECODING_UICOMPONENT_HPP
