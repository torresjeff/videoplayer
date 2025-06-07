#include "MiniUI/AudioRenderer.hpp"

#include <iostream>

namespace miniui {

AudioRenderer::AudioRenderer() {
}

AudioRenderer::~AudioRenderer() {

}

bool AudioRenderer::Initialize() {
    return true;
}

void AudioRenderer::Destroy() {
}

Uint16 ToSDLAudioFormat(AudioFormat audioFormat) {
    switch (audioFormat) {
        case AUDIO_FMT_U8: return AUDIO_U8;
        case AUDIO_FMT_S16: return AUDIO_S16SYS;
        case AUDIO_FMT_S32: return AUDIO_S32SYS;
        case AUDIO_FMT_FLT: return AUDIO_F32SYS;
        default:
            std::cerr << "Unsupported AudioFormat " << audioFormat << " (are you using planar audio?)" << std::endl;
            return -1;
    }
}

AudioFormat ToDecoderAudioFormat(Uint16 audioFormat) {
    switch (audioFormat) {
        case AUDIO_U8: return AUDIO_FMT_U8;
        case AUDIO_S16SYS: return AUDIO_FMT_S16;
        case AUDIO_S32SYS: return AUDIO_FMT_S32;
        case AUDIO_F32SYS: return AUDIO_FMT_FLT;
        default:
            std::cerr << "Unsupported AudioFormat " << audioFormat << " (are you using planar audio?)" << std::endl;
            return AUDIO_FMT_NONE;
    }

}

void AudioRenderer::Configure(AudioConfig& audioConfig) {
    mDesired.freq = audioConfig.sampleRate;
    mDesired.channels = audioConfig.channels;
    mDesired.samples = audioConfig.samples;
    mDesired.format = ToSDLAudioFormat(audioConfig.audioFormat);

    SDL_OpenAudioDevice(
        nullptr,
        0,
        &mDesired,
        &mObtained,
        0
    );

    audioConfig.sampleRate = mObtained.freq;
    audioConfig.channels = mObtained.channels;
    audioConfig.samples = mObtained.samples;
    audioConfig.audioFormat = ToDecoderAudioFormat(mObtained.format);
}


void AudioRenderer::Start() {
}

void AudioRenderer::Stop() {
}

void AudioRenderer::QueueAudioSample(AudioSample&& audioSample) {
}


}
