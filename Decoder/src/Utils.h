#ifndef VIDEODECODING_UTILS_H
#define VIDEODECODING_UTILS_H

#include "Decoder/Video.h"
extern "C" {
#include <libavutil/avutil.h>
}

extern AVPixelFormat toAVPixelFormat(PixelFormat pixelFormat);
extern PixelFormat toPixelFormat(int pixelFormat);
extern PictureType toPictureType(AVPictureType pictureType);

#endif //VIDEODECODING_UTILS_H
