#ifndef VIDEODECODING_VIDEOPLAYERWINDOW_HPP
#define VIDEODECODING_VIDEOPLAYERWINDOW_HPP

#include <Decoder/Decoder.hpp>

#include <MiniUI/MiniUI.hpp>
#include <MiniUI/Window.hpp>
#include <MiniUI/AudioRenderer.hpp>
#include <MiniUI/VideoRenderer.hpp>

#include <filesystem>
#include <iostream>


class VideoPlayerWindow : public miniui::Window, public std::enable_shared_from_this<VideoPlayerWindow>, public IPlaybackCallbacks {
    std::unique_ptr<Decoder> mDecoder;
    std::shared_ptr<miniui::AudioRenderer> mAudioRenderer;
    std::shared_ptr<miniui::VideoRenderer> mVideoRenderer;

    Format mFormat{};
    miniui::AudioConfig audioConfig{};
    miniui::MediaSynchronizer* mediaSynchronizer;
public:
    bool Initialize() override {
        char** args = miniui::MiniUI::Instance().Argv();
        std::filesystem::path videoFilePath{args[1]};
        const auto title = std::string{"Video Player: "} + videoFilePath.filename().generic_string();
        SetTitle(title);

        auto& componentRegistry = miniui::MiniUI::Instance().ComponentRegistry();
        mediaSynchronizer = new miniui::MediaSynchronizer;
        mAudioRenderer = componentRegistry.Instantiate<miniui::AudioRenderer>("AudioRenderer", mediaSynchronizer);
        mVideoRenderer = componentRegistry.Instantiate<miniui::VideoRenderer>("VideoRenderer", this, mediaSynchronizer);
        mVideoRenderer->Start();

        mFormat.pixelFormat = PIXEL_FORMAT_YUV420P;
        mFormat.sampleRate = 44100;
        mFormat.channels = 2;
        mFormat.audioFormat = AUDIO_FMT_FLT;
        mDecoder = CreateDecoder(args[1]);
        // ⚠️ shared_from_this() only works if the object is already managed by a shared_ptr.
        mDecoder->SetPlaybackCallbackListener(shared_from_this());
        mDecoder->Configure(mFormat);

        audioConfig.sampleRate = mFormat.sampleRate;
        audioConfig.channels = mFormat.channels;
        audioConfig.audioFormat = mFormat.audioFormat;
        audioConfig.samples = 1024;
        mAudioRenderer->Configure(audioConfig);
        mAudioRenderer->Start();
        mDecoder->Start();


        return true;
    }

    void Destroy() override {
        delete mediaSynchronizer;
    }

    void OnVideoSample(VideoSample&& videoSample) override {
        // std::cout << "Received frame. "
        //           << "Frame type: " << videoSample.GetPictureTypeChar()
        //           << ", key frame: " << videoSample.keyFrame
        //           << ", PTS: " << videoSample.pts
        //           << ", width: " << videoSample.width
        //           << ", height: " << videoSample.height
        //           << std::endl;
        mVideoRenderer->QueueVideoSample(std::move(videoSample));
    }

    void OnAudioSample(AudioSample&& audioSample) override {
        // std::cout << "Received audio: "
        //           << "\n\tSample rate: " << audioSample.sampleRate
        //           << "\n\tChannels: " << audioSample.channels
        //           << "\n\tSamples: " << audioSample.samples
        //           << "\n\tAudio format: " << audioSample.audioFormat
        //           << "\n\tPTS: " << audioSample.pts
        //           << "\n\tSize (bytes): " << audioSample.size
        //           << std::endl;

        mAudioRenderer->QueueAudioSample(std::move(audioSample));
    }

};

#endif //VIDEODECODING_VIDEOPLAYERWINDOW_HPP
