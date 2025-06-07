#ifndef VIDEODECODING_DECODERIMPL_HPP
#define VIDEODECODING_DECODERIMPL_HPP

#include "Decoder/Decoder.hpp"
#include "Decoder/IPlaybackCallbacks.hpp"

#include <atomic>
#include <exception>
#include <optional>
#include <string>

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libswscale/swscale.h>
#include <libswresample/swresample.h>
}



class DecoderImpl : public Decoder {
public:
    explicit DecoderImpl(std::string uri);
    DecoderImpl(std::string uri, std::shared_ptr<IPlaybackCallbacks> callbacks);

    ~DecoderImpl();

    /**
     * Specify certain configuration parameters that affect how the images are decoded.
     *
     * This method will populate the format.fps value, overwriting any value that's already there.
     */
    void Configure(Format& format) override;
    /**
     * Must call Configure prior to Start in order to initialize codec parameters.
     */
    void Start() override;

    void Stop() override;

    void SetPlaybackCallbackListener(std::shared_ptr<IPlaybackCallbacks> playbackCallbackHandler) override;

private:
    enum CodecState {
        UNKNOWN = -1,
        ERROR,
        INITIALIZED,
        CONFIGURED,
        STOPPED,
        RUNNING
    };

    std::string mUri;
    std::shared_ptr<IPlaybackCallbacks> mPlaybackCallbacks;
    std::optional<Format> mFormat = std::nullopt;
    std::atomic<CodecState> mCodecState = UNKNOWN;

    AVFormatContext* mFormatContext{};

    // Video
    AVCodecContext* mVideoCodecContext{};
    const AVCodec* mVideoCodec{};
    SwsContext* mSwsContext{};
    int mVideoStreamIndex{-1};

    // Audio
    AVCodecContext* mAudioCodecContext{};
    const AVCodec* mAudioCodec{};
    SwrContext* mSwrContext{};
    int mAudioStreamIndex{-1};
    AVChannelLayout* inChannelLayout{};
    AVChannelLayout* outChannelLayout{};

private:
    VideoSample CreateVideoSample(const AVFrame* frame) const;
    void ProcessVideo(AVPacket* packet, AVFrame* frame) const;

    AudioSample CreateAudioSample(const AVFrame* frame) const;
    void ProcessAudio(AVPacket* packet, AVFrame* frame) const;
};

#endif //VIDEODECODING_DECODERIMPL_HPP
