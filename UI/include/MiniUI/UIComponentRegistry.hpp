#ifndef VIDEODECODING_UICOMPONENTREGISTRY_HPP
#define VIDEODECODING_UICOMPONENTREGISTRY_HPP

#include "UIComponent.hpp"

#include <SDL.h>

#include <unordered_map>
#include <string>

namespace miniui {

class UIComponentRegistry {
public:
    UIComponentRegistry() = default;
    ~UIComponentRegistry() = default;

    void RegisterComponent(std::shared_ptr<UIComponent> component);
    void DeregisterComponent(std::string id);

    void UpdateAll(float deltaTime);
    void RenderAll();

    // Dispatch event to all components that are registered
    void DispatchEvent(const SDL_Event& event);

private:
    std::unordered_map<std::string, std::shared_ptr<UIComponent>> mComponents;
};

}

#endif //VIDEODECODING_UICOMPONENTREGISTRY_HPP
