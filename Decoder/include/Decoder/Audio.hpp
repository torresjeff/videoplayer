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

/**
 * AudioSample is actually an audio frame containing one sample per channel.
 */
struct AudioSample final {
    AudioSample() = default;

    /**
     * Avoid copying audio samples as this is an expensive operation. Always choose to move where possible.
     * @param other audio sample to copy.
     */
    AudioSample(const AudioSample& other);
    AudioSample(AudioSample&& other) noexcept;

    AudioSample& operator=(const AudioSample& other);
    AudioSample& operator=(AudioSample&& other) noexcept;

    ~AudioSample();

    // Samples per second. E.g. 44100 Hz.
    // Note that this is the sample rate per channel (e.g. in stereo, each channel would have 44.1kHz sample rate)
    int sampleRate{};
    int channels{};
    // How many audio samples are in this audio frame per channel (total samples divided by channel count)
    uint16_t samples{};
    AudioFormat audioFormat{};
    int64_t pts{};
    double timebase{};

    /**
     * Audio samples can be in an interleaved format (i.e. multiplexed) or in a planar format (using a separate
     * buffers for each channel, e.g. one for the left side and another one for the right side of stereo).
     *
     * data[0] contains the entire audio sample for interleaved formats.
     * For planar formats, data[0], data[1], etc. contain separate channel data. Use `channels` to determine how many
     * planes `data` has.
     */
    uint8_t** data{};

    /**
     * Size in bytes of each audio channel's data. size (bytes) = samples * bytesPerSample * channels, where:
     * channels = 1 for planar formats, or equal to the total number of channels for interleaved formats,
     * bytesPerSample = depends on the AudioFormat of the audio, see @ref AudioFormat.
     *
     * For interleaved audio formats, this is the total size of the buffer.
     * For planar audio, each channel must be the same size.
     */
    int size{};
    bool eof{};
};

#endif // VIDEODECODING_AUDIO_H
