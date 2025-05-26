#ifndef VIDEODECODING_UICOMPONENTREGISTRY_HPP
#define VIDEODECODING_UICOMPONENTREGISTRY_HPP

#include "UIComponent.hpp"

#include <SDL.h>

#include <unordered_map>
#include <string>

namespace miniui {

template<typename T>
concept UIComponentType = std::derived_from<T, UIComponent>;

class UIComponentRegistry {
public:
    UIComponentRegistry() = default;
    ~UIComponentRegistry() = default;

    template<UIComponentType T, typename... Args>
    std::shared_ptr<T> Instantiate(std::string id, Args&&... args) {
        std::shared_ptr<T> uiComponent = std::make_shared<T>(std::forward<Args>(args)...);
        uiComponent->mId = id;

        if (!uiComponent->Initialize()) {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Could not initialize component %s", uiComponent->Id().c_str());
            return nullptr;
        }

        RegisterComponent(uiComponent);
        uiComponent->mInitialized = true;

        return uiComponent;
    }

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
