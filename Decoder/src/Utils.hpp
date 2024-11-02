#ifndef VIDEODECODING_UTILS_HPP
#define VIDEODECODING_UTILS_HPP

#include "Decoder/Video.hpp"
extern "C" {
#include <libavutil/avutil.h>
}

extern AVPixelFormat toAVPixelFormat(PixelFormat pixelFormat);
extern PixelFormat toPixelFormat(int pixelFormat);
extern PictureType toPictureType(AVPictureType pictureType);

#endif // VIDEODECODING_UTILS_HPP
