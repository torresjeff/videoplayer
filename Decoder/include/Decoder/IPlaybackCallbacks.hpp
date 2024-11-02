#ifndef VIDEODECODING_IPLAYBACKCALLBACKS_H
#define VIDEODECODING_IPLAYBACKCALLBACKS_H

#include <memory>

class VideoSample;
class AudioSample;

class IPlaybackCallbacks {
public:
    virtual void onVideoSample(VideoSample videoSample) = 0;
    virtual void onAudioSample(AudioSample videoSample) = 0;
};

#endif //VIDEODECODING_IPLAYBACKCALLBACKS_H
