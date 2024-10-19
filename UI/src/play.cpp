#include <iostream>
#include <thread>

#include <Decoder/Decoder.h>
#include <Decoder/Format.h>
#include <Decoder/IPlaybackCallbacks.h>
#include <Decoder/Audio.h>
#include <Decoder/Video.h>
#include <UI/Window.h>

class PlaybackCallbackHandler : public IPlaybackCallbacks {
public:
    PlaybackCallbackHandler(Window* w) : mWindow(w) {}

    void onVideoSample(VideoSample videoSample) {
//        std::cout << "Received frame. "
//                << "Frame type: " << videoSample.GetPictureTypeChar()
//                << ", key frame: " << videoSample.keyFrame
//                << ", PTS: " << videoSample.pts
//                << ", width: " << videoSample.width
//                << ", height: " << videoSample.height
//                << std::endl;

        mWindow->QueueVideoSample(videoSample);
    }

    void onAudioSample(AudioSample audioSample) {
    }
private:
    Window* mWindow;
};

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <path_to_video_file>" << std::endl;
        return -1;
    }


    Decoder decoder(argv[1]);
    Format format;
    format.pixelFormat = PIXEL_FORMAT_YUV420P;
    decoder.Configure(format);

    Window window("Video player", format.width, format.height);
    decoder.SetPlaybackCallbackListener(std::make_shared<PlaybackCallbackHandler>(&window));
    std::cout << "playground: fps: " << format.fps << std::endl;
    std::cout << "playground: width: " << format.width << std::endl;
    std::cout << "playground: height: " << format.height << std::endl;

    std::thread decoderThread([&decoder]() {
        // Start decoding frames, we should receive them in the callbacks in PlaybackCallbackHandler
        decoder.Start();
    });

    while (window.IsRunning()) {
        window.Poll();
    }

    decoder.Stop();

    decoderThread.join();

    return 0;
}
