#ifndef VIDEODECODING_IPLAYBACKCALLBACKS_H
#define VIDEODECODING_IPLAYBACKCALLBACKS_H

#include "Decoder/Video.hpp"
#include "Decoder/Audio.hpp"

class IPlaybackCallbacks {
public:
    virtual ~IPlaybackCallbacks() = default;

    virtual void OnVideoSample(VideoSample&& videoSample) = 0;
    virtual void OnAudioSample(AudioSample&& videoSample) = 0;
    virtual void OnEOF() = 0;
};

#endif // VIDEODECODING_IPLAYBACKCALLBACKS_H
