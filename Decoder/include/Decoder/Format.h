#ifndef VIDEODECODING_FORMAT_H
#define VIDEODECODING_FORMAT_H

enum PixelFormat {
    PIXEL_FORMAT_NONE = -1,
    PIXEL_FORMAT_YUV420P
};

struct Format {
    // The pixel mFormat in which we want to receive the video samples
    PixelFormat pixelFormat = PIXEL_FORMAT_NONE;
    // The frames per second. This should not be set by the client.
    double fps = 0.0;
    int width = 0;
    int height = 0;
};

#endif //VIDEODECODING_FORMAT_H
