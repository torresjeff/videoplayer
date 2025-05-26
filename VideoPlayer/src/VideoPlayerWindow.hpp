#ifndef VIDEODECODING_VIDEOPLAYERWINDOW_HPP
#define VIDEODECODING_VIDEOPLAYERWINDOW_HPP

#include <Decoder/Decoder.hpp>

#include <MiniUI/MiniUI.hpp>
#include <MiniUI/Window.hpp>

#include <filesystem>

class VideoPlayerWindow : public miniui::Window {
    std::unique_ptr<Decoder> mDecoder;
public:
    bool Initialize() override {
        char** args = miniui::MiniUI::Instance().Argv();
        std::filesystem::path videoFilePath{args[1]};
        auto title = std::string{"Video Player: "} + videoFilePath.filename().generic_string();
        SetTitle(title);
        mDecoder = CreateDecoder(args[1]);
        return true;
    }

    void Update(float deltaTime) override {

    }

    void Render() override {

    }

    void Destroy() override {

    }


};

#endif //VIDEODECODING_VIDEOPLAYERWINDOW_HPP
