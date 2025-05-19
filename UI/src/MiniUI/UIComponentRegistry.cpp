#include "MiniUI/UIComponentRegistry.hpp"

namespace miniui {

void UIComponentRegistry::RegisterComponent(std::shared_ptr<UIComponent> component) {
    mComponents[component->Id()] = component;
    component->Initialize();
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
