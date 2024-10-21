#include <iostream>
#include <thread>
#include <utility>

#include "Decoder/Audio.h"
#include "Decoder/IPlaybackCallbacks.h"
#include "Decoder/Video.h"

#include "UI/VideoRenderer.h"

#include "VideoPlayerApp.h"

using ui::VideoRenderer;
using ui::Window;

class PlaybackCallbackHandler : public IPlaybackCallbacks {
public:
    explicit PlaybackCallbackHandler(std::shared_ptr<VideoRenderer> videoRenderer) : mVideoRenderer(std::move(videoRenderer)) {}

    // A nullptr videoSample indicates the end of the video stream.
    void onVideoSample(VideoSample videoSample) override {
//        std::cout << "Received frame. "
//                << "Frame type: " << videoSample.GetPictureTypeChar()
//                << ", key frame: " << videoSample.keyFrame
//                << ", PTS: " << videoSample.pts
//                << ", width: " << videoSample.width
//                << ", height: " << videoSample.height
//                << std::endl;

        mVideoRenderer->QueueVideoSample(videoSample);
    }

    void onAudioSample(AudioSample audioSample) override {
    }
private:
    std::shared_ptr<VideoRenderer> mVideoRenderer;
};

VideoPlayerWindow::VideoPlayerWindow(std::string title) : Window(std::move(title)) {
}


VideoPlayerApp::VideoPlayerApp() : mPlayerWindow(VideoPlayerWindow("Video player")) {
    mPlayerWindow.BringToFront();
}

void VideoPlayerApp::Play(std::string uri) {
    Decoder decoder(uri);
    Format format;
    format.pixelFormat = PIXEL_FORMAT_YUV420P;
    decoder.Configure(format);

    mPlayerWindow.SetWindowSize(format.width, format.height);

    std::shared_ptr<VideoRenderer> videoRenderer = std::make_shared<VideoRenderer>(&mPlayerWindow);
    decoder.SetPlaybackCallbackListener(std::make_shared<PlaybackCallbackHandler>(videoRenderer));
    std::cout << "play: fps: " << format.fps << std::endl;
    std::cout << "play: width: " << format.width << std::endl;
    std::cout << "play: height: " << format.height << std::endl;

    std::thread decoderThread([&decoder]() {
        // Start decoding frames, we should receive them in the callbacks in PlaybackCallbackHandler
        decoder.Start();
    });

    std::thread renderingThread([&videoRenderer]() {
        videoRenderer->Start();
    });

    while (mPlayerWindow.IsRunning()) {
        mPlayerWindow.Poll();
    }

    decoder.Stop();
    videoRenderer->Stop();

    decoderThread.join();
    renderingThread.join();
}



