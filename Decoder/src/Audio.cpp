#include "Decoder/Audio.hpp"

#include "Utils.hpp"

extern "C" {
#include <libavutil/samplefmt.h>
}

AudioSample::AudioSample(const AudioSample& other) : sampleRate{other.sampleRate},
                                                     channels{other.channels},
                                                     samples{other.samples},
                                                     audioFormat{other.audioFormat},
                                                     pts{other.pts},
                                                     timebase{other.timebase},
                                                     size{other.size},
                                                     eof{other.eof} {
    av_samples_alloc_array_and_samples(
        &data,
        &size,
        channels,
        samples,
        ToAVSampleFormat(audioFormat),
        0
    );

    av_samples_copy(
        data,
        other.data,
        0,
        0,
        samples,
        channels,
        ToAVSampleFormat(audioFormat)
    );
}

AudioSample::AudioSample(AudioSample&& other) noexcept : sampleRate{other.sampleRate},
                                                         channels{other.channels},
                                                         samples{other.samples},
                                                         audioFormat{other.audioFormat},
                                                         pts{other.pts},
                                                         timebase{other.timebase},
                                                         data{other.data},
                                                         size{other.size},
                                                         eof{other.eof} {
    other.sampleRate = 0;
    other.channels = 0;
    other.samples = 0;
    other.audioFormat = AUDIO_FMT_NONE;
    other.pts = 0;
    other.timebase = 0;
    other.data = nullptr;
    other.size = 0;
}

AudioSample& AudioSample::operator=(const AudioSample& other) {
    if (this != &other) {
        // Free any current stored data
        if (data != nullptr) {
            av_freep(&data[0]);
            av_freep(&data);
        }

        sampleRate = other.sampleRate;
        channels = other.channels;
        samples = other.samples;
        audioFormat = other.audioFormat;
        pts = other.pts;
        timebase = other.timebase;
        size = other.size;
        eof = other.eof;


        av_samples_alloc_array_and_samples(
            &data,
            &size,
            channels,
            samples,
            ToAVSampleFormat(audioFormat),
            0
        );

        av_samples_copy(
            data,
            other.data,
            0,
            0,
            samples,
            channels,
            ToAVSampleFormat(audioFormat)
        );
    }

    return *this;
}

AudioSample& AudioSample::operator=(AudioSample&& other) noexcept {
    if (this != &other) {
        // Free any current stored data
        if (data != nullptr) {
            av_freep(&data[0]);
            av_freep(&data);
        }

        sampleRate = other.sampleRate;
        channels = other.channels;
        samples = other.samples;
        audioFormat = other.audioFormat;
        pts = other.pts;
        timebase = other.timebase;
        data = other.data;
        size = other.size;
        eof = other.eof;

        other.sampleRate = 0;
        other.channels = 0;
        other.samples = 0;
        other.audioFormat = AUDIO_FMT_NONE;
        other.pts = 0;
        other.timebase = 0;
        other.data = nullptr;
        other.size = 0;
    }

    return *this;
}

AudioSample::~AudioSample() {
    if (data != nullptr) {
        av_freep(&data[0]);
        av_freep(&data);
    }
}
