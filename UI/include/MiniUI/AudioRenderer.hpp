#ifndef AUDIORENDERER_HPP
#define AUDIORENDERER_HPP

#include "ThreadSafeDeque.hpp"
#include "UIComponent.hpp"

#include "Decoder/Audio.hpp"

#include <SDL_audio.h>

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
    ~AudioRenderer() override;

    bool Initialize() override;
    void Destroy() override;

    void Configure(AudioConfig& audioConfig);
    void Start();
    void Stop();

    void QueueAudioSample(AudioSample&& audioSample);

    // bool HandleEvent(const SDL_Event& event) override;

private:
    ThreadSafeDeque<AudioSample> mAudioSampleBuffer;
    SDL_AudioSpec mDesired;
    SDL_AudioSpec mObtained;
    std::atomic<bool> mIsRunning = false;
};

}

#endif //AUDIORENDERER_HPP
