#ifndef VIDEODECODING_VIDEOPLAYERAPP_H
#define VIDEODECODING_VIDEOPLAYERAPP_H

#include "Decoder/Decoder.h"

#include "UI/App.h"
#include "UI/Window.h"

class VideoPlayerWindow : public ui::Window {
public:
    explicit VideoPlayerWindow(std::string title);
};

class VideoPlayerApp : public ui::App {
public:
    VideoPlayerApp();

    void Play(std::string uri);
private:
    VideoPlayerWindow mPlayerWindow;
};


#endif //VIDEODECODING_VIDEOPLAYERAPP_H
