#include "MiniUI/AudioRenderer.hpp"

#include <algorithm>
#include <iostream>
#include <thread>

namespace miniui {

AudioRenderer::AudioRenderer() {
}

AudioRenderer::AudioRenderer(MediaSynchronizer* mediaSynchronizer) : mMediaSynchronizer(mediaSynchronizer) {
}

AudioRenderer::~AudioRenderer() {
    if (mDeviceId != 0) {
        SDL_CloseAudioDevice(mDeviceId);
    }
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
    // SDL_AudioSpec.samples indicates the audio buffer size in audio FRAMES (not individual samples).
    // It defines how many sample frames the audio buffer should hold.
    // A sample frame contains one sample for each channel (so for stereo, one frame = 2 samples).
    // It determines the size of the audio callback buffer that SDL will pass to your audio callback function.
    // This means that the total buffer size (in bytes) of SDL's audio buffer will be: samples (frames) * channels * audioFormat-defined size (e.g. 4 for float, 2 for S16)
    mDesired.samples = audioConfig.samples;
    mDesired.format = ToSDLAudioFormat(audioConfig.audioFormat);
    mDesired.callback = AudioRenderer::AudioCallback;
    mDesired.userdata = this;

    // After this call, mObtained will contain the actual SDL_AudioSpec supported by the audio device.
    mDeviceId = SDL_OpenAudioDevice(
        nullptr,
        0,
        &mDesired,
        &mObtained,
        0
    );

    if (mDeviceId == 0) {
        throw  AudioRendererException(std::string{"Couldn't open audio device! "} + SDL_GetError());
    }

    audioConfig.sampleRate = mObtained.freq;
    audioConfig.channels = mObtained.channels;
    audioConfig.samples = mObtained.samples;
    audioConfig.audioFormat = ToDecoderAudioFormat(mObtained.format);
}

void AudioRenderer::AudioCallback(void* userData, Uint8* stream, int len) {
    auto* self = static_cast<AudioRenderer*>(userData);

    // While there's still space left in the buffer (i.e. we haven't filled `len` bytes in `stream`), then keep popping samples
    // off the buffer and feeding them to the SDL audio buffer
    int bytesFilled = 0;
    while (bytesFilled < len) {
        if (!self->mCurrentAudioSample.has_value()) {
            self->mCurrentAudioSample = self->mAudioSampleBuffer.try_pop_front();
            if (self->mCurrentAudioSample.has_value()) {
                self->mCurrentAudioSamplePos = 0;
            }
        }

        if (self->mCurrentAudioSample.has_value()) {
            const auto& currentAudioSample = self->mCurrentAudioSample.value();
            if (currentAudioSample.eof) {
                SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Received EOF audio sample. Stopping AudioRenderer!" );

                if (self->mMediaSynchronizer) {
                    // Signal that we're no longer going to update this clock so if anyone's waiting on us, they don't block
                    self->mMediaSynchronizer->Detach();
                }
                // Fill with silence
                SDL_memset(stream + bytesFilled, 0, len - bytesFilled);
                self->Stop();
                break;
            }

            // Calculate how many bytes to copy: either remaining space in output buffer or remaining bytes in current sample,
            // whichever is smallest.
            int bytesToFill = std::min(len - bytesFilled, currentAudioSample.size - self->mCurrentAudioSamplePos);

            // Noticed that I'm receiving some audio samples from FFmpeg with size 0. It's usually the last sample in the audio stream.
            if (bytesToFill != 0) {
                // SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Filling SDL audio buffer. Requested size: %d, bytes filled so far: %d, will fill: %d next"
                //     ", after this operation we will have filled: %d", len, bytesFilled, bytesToFill, bytesFilled + bytesToFill);
                std::memcpy(stream + bytesFilled, currentAudioSample.data[0] + self->mCurrentAudioSamplePos, bytesToFill);
                self->mCurrentAudioSamplePos += bytesToFill;
                bytesFilled += bytesToFill;
            }

            if (self->mCurrentAudioSamplePos >= currentAudioSample.size) {
                if (self->mMediaSynchronizer) {
                    auto currentSamplePts = (long long) (1000 * currentAudioSample.pts * currentAudioSample.timebase);

                    // SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Setting MediaSynchronizer timestamp in ms. Current time ms: %lld"
                    //     ", current audio sample pts: %lld",
                    //     currentTimeMs, currentSamplePts);
                    self->mMediaSynchronizer->UpdateTimeMs(currentSamplePts);
                }

                self->mCurrentAudioSample = std::nullopt;
                self->mCurrentAudioSamplePos = 0;
            }

        } else {
            SDL_LogInfo(SDL_LOG_CATEGORY_APPLICATION, "Nothing in the buffer, filling buffer with silence. Buffer size: %d"
                ", starting from: %d, until: %d", len, bytesFilled, len - bytesFilled);

            // Fill with silence if there's nothing in the buffer.
            // TODO: the value of silence depends on the audio format. Generalize this!
            //  If it's signed, then the value of silence is 0.
            //  Do not fill the whole buffer, but just part of it so that we can push some data when we have it available.
            SDL_memset(stream + bytesFilled, 0, len - bytesFilled);
            bytesFilled += len - bytesFilled;
        }

    }
}

void AudioRenderer::Start() {
    mIsRunning.store(true);
    SDL_PauseAudioDevice(mDeviceId, 0);
}

void AudioRenderer::Stop() {
    mIsRunning.store(false);
    SDL_PauseAudioDevice(mDeviceId, 1);
}

void AudioRenderer::QueueAudioSample(AudioSample&& audioSample) {
    mAudioSampleBuffer.push_back(std::move(audioSample));
}


}
