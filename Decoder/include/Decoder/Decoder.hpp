#ifndef VIDEODECODING_DECODER_H
#define VIDEODECODING_DECODER_H

#include "IPlaybackCallbacks.hpp"
#include "Format.hpp"

#include <exception>
#include <memory>
#include <string>

class Decoder {
public:
    virtual ~Decoder() = default;

    /**
     * Specify certain configuration parameters that affect how the images are decoded.
     */
    virtual void Configure(Format& format) = 0;

    /**
     * Must call Configure prior to Start in order to initialize codec parameters.
     * Creates a worker thread that handles the decoding.
     */
    virtual void Start() = 0;

    virtual void Stop() = 0;

    /**
     * These callbacks are invoked from the same thread that was launched with `Start`.
     */
    virtual void SetPlaybackCallbackListener(std::shared_ptr<IPlaybackCallbacks> playbackCallbackHandler) = 0;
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

std::unique_ptr<Decoder> CreateDecoder(std::string uri);

#endif // VIDEODECODING_DECODER_H
