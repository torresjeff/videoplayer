#ifndef VIDEODECODING_AUDIO_H
#define VIDEODECODING_AUDIO_H

#include <cstdint>

enum AudioFormat {
    // Based on libavutil/samplefmt.h AVSampleFormat's values
    AUDIO_FMT_NONE = -1,
    AUDIO_FMT_U8, ///< unsigned 8 bits
    AUDIO_FMT_S16, ///< signed 16 bits
    AUDIO_FMT_S32, ///< signed 32 bits
    AUDIO_FMT_FLT, ///< float
    AUDIO_FMT_DBL, ///< double

    AUDIO_FMT_U8P, ///< unsigned 8 bits, planar
    AUDIO_FMT_S16P, ///< signed 16 bits, planar
    AUDIO_FMT_S32P, ///< signed 32 bits, planar
    AUDIO_FMT_FLTP, ///< float, planar
    AUDIO_FMT_DBLP, ///< double, planar
    AUDIO_FMT_S64, ///< signed 64 bits
    AUDIO_FMT_S64P ///< signed 64 bits, planar
};

struct AudioSample final {
    ~AudioSample();

    // samples per second. E.g. 44100 Hz
    int frequency{};
    uint8_t channels{};
    // Audio buffer size in sample FRAMES (total samples divided by channel count)
    uint16_t samples{};
    AudioFormat audioFormat{};
    uint8_t* data{};
};

#endif // VIDEODECODING_AUDIO_H
