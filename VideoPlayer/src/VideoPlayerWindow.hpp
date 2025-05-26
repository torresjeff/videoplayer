#ifndef VIDEODECODING_VIDEOPLAYERWINDOW_HPP
#define VIDEODECODING_VIDEOPLAYERWINDOW_HPP

#include <Decoder/Decoder.hpp>

#include <MiniUI/MiniUI.hpp>
#include <MiniUI/Window.hpp>

class VideoPlayerWindow : public miniui::Window {
    std::unique_ptr<Decoder> mDecoder;
public:
    bool Initialize() override {
        char** args = miniui::MiniUI::Instance().Argv();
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
