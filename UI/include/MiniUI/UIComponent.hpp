#ifndef VIDEODECODING_UICOMPONENT_HPP
#define VIDEODECODING_UICOMPONENT_HPP

#include <SDL.h>

#include <string>

namespace miniui {

class UIComponent {
    // Allow UIComponentRegistry to set the ID, but we don't want users to change this how they please,
    // because changing ID would require remapping all stored IDs.
    friend class UIComponentRegistry;

public:
    explicit UIComponent();
    virtual ~UIComponent() = default;

    // Lifecycle methods
    virtual bool Initialize() = 0;
    virtual void Update(float deltaTime) = 0;
    virtual void Render() = 0;
    virtual void Destroy() = 0;

    // TODO: do not leak the SDL_Event type. We have to do some sort of translation from SDL_Events to our own type
    virtual bool HandleEvent(const SDL_Event& event) { return false; }

    std::string Id() const { return mId; }
    bool IsInitialized() const { return mInitialized; }
protected:
    std::string mId;
private:
    bool mInitialized;
};

}


#endif //VIDEODECODING_UICOMPONENT_HPP
