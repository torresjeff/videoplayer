#include "VideoPlayerWindow.hpp"

#include <MiniUI/MiniUI.hpp>

int main(int argc, char** argv) {
    auto& miniUi = miniui::MiniUI::Instance();
    miniUi.Initialize(argc, argv);

    auto uiComponentRegistry = miniUi.ComponentRegistry();
    uiComponentRegistry.Instantiate<VideoPlayerWindow>("MainWindow");

    miniUi.Run();
}