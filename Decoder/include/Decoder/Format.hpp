#ifndef FORMAT_HPP
#define FORMAT_HPP

#include "Video.hpp"
#include "Audio.hpp"

struct Format {
    /// Video
    // The pixel mFormat in which we want to receive the video samples
    PixelFormat pixelFormat = PIXEL_FORMAT_NONE;
    // The frames per second. This should not be set by the client.
    double fps{};
    int width{};
    int height{};

    /// Audio
    /// Set these to the desired output format for audio (sample rate, channels, audio format)
    int sampleRate{};
    uint8_t channels{};
    AudioFormat audioFormat;
};

#endif //FORMAT_HPP
