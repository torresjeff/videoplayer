#ifndef VIDEODECODING_UTILS_HPP
#define VIDEODECODING_UTILS_HPP

#include "Decoder/Video.hpp"
extern "C" {
#include <libavutil/avutil.h>
}

extern AVPixelFormat ToAVPixelFormat(PixelFormat pixelFormat);
extern PixelFormat ToPixelFormat(int pixelFormat);
extern PictureType ToPictureType(AVPictureType pictureType);

#endif // VIDEODECODING_UTILS_HPP
