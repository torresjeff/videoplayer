#ifndef VIDEODECODING_DECODER_H
#define VIDEODECODING_DECODER_H

#include <atomic>
#include <exception>
#include <optional>
#include <string>
extern "C" {
// Need this in order to use the AVPixelFormat enum type in the parameter list of methods
#include <libavutil/avutil.h>
}

#include "Video.hpp"

class AVCodec;
class AVCodecContext;
class AVFormatContext;
class AVFrame;
class IPlaybackCallbacks;

class SwsContext;

class Decoder {
public:
    explicit Decoder(std::string uri);
    Decoder(std::string uri, std::shared_ptr<IPlaybackCallbacks> callbacks);

    ~Decoder();

    /**
     * Specify certain configuration parameters that affect how the images are decoded.
     *
     * This method will populate the format.fps value, overwriting any value that's already there.
     */
    void Configure(Format& format);
    /**
     * Must call Configure prior to Start in order to initialize codec parameters.
     */
    void Start();

    void Stop();

    void SetPlaybackCallbackListener(std::shared_ptr<IPlaybackCallbacks> playbackCallbackHandler);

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

    AVFormatContext* mFormatContext = nullptr;
    AVCodecContext* mCodecContext = nullptr;
    const AVCodec* mCodec = nullptr;
    int mVideoStreamIndex = 0;
    SwsContext* mSwsContext = nullptr;

private:
    AVUniquePtr<uint8_t> CreateImageBuffer(int imageSizeInBytes, AVFrame* targetFrame) const;
    void ConvertImageToTargetFormat(AVFrame* targetFrame, AVPixelFormat targetFormat, const uint8_t* buffer, const AVFrame* srcFrame) const;
};

class DecoderException : public std::exception {
public:
    explicit DecoderException(std::string msg) : message(std::move(msg)) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
private:
    std::string message;
};

#endif // VIDEODECODING_DECODER_H
