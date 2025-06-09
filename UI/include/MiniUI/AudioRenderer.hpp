#ifndef AUDIORENDERER_HPP
#define AUDIORENDERER_HPP

#include "ThreadSafeDeque.hpp"
#include "UIComponent.hpp"

#include "Decoder/Audio.hpp"

#include <SDL_audio.h>

#include "Clock.hpp"

#define DEFAULT_AUDIO_BUFFER_SIZE 512

namespace miniui {

class Window;


struct AudioConfig {
    int sampleRate;
    int channels;
    uint16_t samples;
    AudioFormat audioFormat;

};

class AudioRenderer : public UIComponent {
public:
    explicit AudioRenderer();
    explicit AudioRenderer(MediaSynchronizer* mediaSynchronizer);
    ~AudioRenderer() override;

    bool Initialize() override;
    void Destroy() override;


    void Configure(AudioConfig& audioConfig);
    void Start();
    void Stop();

    void QueueAudioSample(AudioSample&& audioSample);

    // bool HandleEvent(const SDL_Event& event) override;

private:
    ThreadSafeDeque<AudioSample> mAudioSampleBuffer{256};
    SDL_AudioSpec mDesired;
    SDL_AudioSpec mObtained;
    SDL_AudioDeviceID mDeviceId;
    std::optional<AudioSample> mCurrentAudioSample;
    int mCurrentAudioSamplePos;
    std::atomic<bool> mIsRunning = false;
    MediaSynchronizer* mMediaSynchronizer{};

private:
    static void AudioCallback(void* userData, Uint8* stream, int len);
};

class AudioRendererException : public std::exception {
public:
    explicit AudioRendererException(std::string msg) : message(std::move(msg)) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
private:
    std::string message;
};


}

#endif //AUDIORENDERER_HPP
