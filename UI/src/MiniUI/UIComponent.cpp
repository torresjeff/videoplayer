#include "MiniUI/MiniUI.hpp"
#include "MiniUI/UIComponent.hpp"

namespace miniui {

UIComponent::UIComponent(std::string id) : mId{ std::move(id) }, mInitialized{ false } {
    MiniUI::Instance().ComponentRegistry().RegisterComponent(std::shared_ptr<UIComponent>{ this });
}


}