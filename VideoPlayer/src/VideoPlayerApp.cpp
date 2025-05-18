#include <Decoder/Audio.hpp>
#include <Decoder/Decoder.hpp>
#include <Decoder/IPlaybackCallbacks.hpp>
#include <Decoder/Video.hpp>
#include <UI/VideoRenderer.hpp>
#include <UI/Window.hpp>

#include "VideoPlayerApp.hpp"

#include <iostream>
#include <thread>

using ui::VideoRenderer;
using ui::Window;

class PlaybackCallbackHandler : public IPlaybackCallbacks {
public:
    explicit PlaybackCallbackHandler(std::shared_ptr<VideoRenderer> videoRenderer) : mVideoRenderer(std::move(videoRenderer)) {}

    void OnVideoSample(VideoSample videoSample) override {
//        std::cout << "Received frame. "
//                << "Frame type: " << videoSample.GetPictureTypeChar()
//                << ", key frame: " << videoSample.keyFrame
//                << ", PTS: " << videoSample.pts
//                << ", width: " << videoSample.width
//                << ", height: " << videoSample.height
//                << std::endl;

        mVideoRenderer->QueueVideoSample(videoSample);
    }

    void OnAudioSample(AudioSample audioSample) override {
    }
private:
    std::shared_ptr<VideoRenderer> mVideoRenderer;
};

VideoPlayerWindow::VideoPlayerWindow(const std::string& title) : Window(std::move(title)) {
}


VideoPlayerApp::VideoPlayerApp() : mPlayerWindow(VideoPlayerWindow("Video player")) {}

void VideoPlayerApp::Play(const std::string& uri) {
    mPlayerWindow.BringToFront();

    auto decoder = CreateDecoder(uri);
    Format format;
    format.pixelFormat = PIXEL_FORMAT_YUV420P;
    decoder->Configure(format);

    mPlayerWindow.SetWindowSize(format.width, format.height);

    std::shared_ptr<VideoRenderer> videoRenderer = std::make_shared<VideoRenderer>(&mPlayerWindow);
    decoder->SetPlaybackCallbackListener(std::make_shared<PlaybackCallbackHandler>(videoRenderer));
    std::cout << "play: fps: " << format.fps << std::endl;
    std::cout << "play: width: " << format.width << std::endl;
    std::cout << "play: height: " << format.height << std::endl;

    std::thread decoderThread([&decoder]() {
        // Start decoding frames, we should receive them in the callbacks in PlaybackCallbackHandler
        decoder->Start();
    });

    std::thread renderingPresenterThread([&videoRenderer]() {
        videoRenderer->Start();
    });

    Run();


    decoder->Stop();
    videoRenderer->Stop();

    decoderThread.join();
    renderingPresenterThread.join();
}
