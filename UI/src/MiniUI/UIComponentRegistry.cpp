#include "MiniUI/UIComponentRegistry.hpp"

namespace miniui {

void UIComponentRegistry::RegisterComponent(std::shared_ptr<UIComponent> component) {
    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "RegisterComponent called!!");
    if (mComponents.find(component->Id()) != mComponents.end()) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Component %s has already been registered, can't register more than once!", component->Id().c_str());
        return;
    }

    SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "RegisterComponent completed!!");
    mComponents[component->Id()] = component;
}

void UIComponentRegistry::DeregisterComponent(std::string id) {
    auto it = mComponents.find(id);
    if (it != mComponents.end()) {
        mComponents.erase(it);
    }
}

void UIComponentRegistry::UpdateAll(float deltaTime) {
    for (auto& component : mComponents) {
        if (component.second->IsInitialized()) {
            component.second->Update(deltaTime);
        }
    }
}

void UIComponentRegistry::RenderAll() {
    for (auto& component : mComponents) {
        if (component.second->IsInitialized()) {
            component.second->Render();
        }
    }
}

void UIComponentRegistry::DispatchEvent(const SDL_Event& event) {
    for (auto& component : mComponents) {
        if (component.second->IsInitialized()) {
            component.second->HandleEvent(event);
        }
    }
}


}
