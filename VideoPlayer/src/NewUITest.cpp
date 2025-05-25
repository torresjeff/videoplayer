#include "VideoPlayerWindow.hpp"

#include <MiniUI/MiniUI.hpp>

#include <string>

int main() {
    auto& miniUi = miniui::MiniUI::Instance();
    miniUi.Initialize();

    auto uiComponentRegistry = miniUi.ComponentRegistry();
    uiComponentRegistry.Instantiate<VideoPlayerWindow>("MainWindow");

    miniUi.Run();
}