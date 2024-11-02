#ifndef VIDEODECODING_VIDEOPLAYERAPP_H
#define VIDEODECODING_VIDEOPLAYERAPP_H

#include "Decoder/Decoder.hpp"
#include "App.hpp"
#include "Window.hpp"

#include <string>

class VideoPlayerWindow : public ui::Window {
public:
    explicit VideoPlayerWindow(const std::string& title);
};

class VideoPlayerApp : public ui::App {
public:
    VideoPlayerApp();

    void Play(const std::string& uri);
private:
    VideoPlayerWindow mPlayerWindow;
};

#endif // VIDEODECODING_VIDEOPLAYERAPP_H
