#ifndef VIDEODECODING_UTILS_HPP
#define VIDEODECODING_UTILS_HPP

#include "Decoder/Audio.hpp"
#include "Decoder/Video.hpp"

extern "C" {
#include <libavutil/avutil.h>
#include <libavutil/samplefmt.h>
}

// Video
extern AVPixelFormat ToAVPixelFormat(PixelFormat pixelFormat);
extern PixelFormat ToPixelFormat(int pixelFormat);
extern PictureType ToPictureType(AVPictureType pictureType);

// Audio
extern AudioFormat ToAudioFormat(int audioFormat);
extern AVSampleFormat ToAVSampleFormat(AudioFormat audioFormat);

#endif // VIDEODECODING_UTILS_HPP
