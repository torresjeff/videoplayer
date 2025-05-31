#include "Decoder/Video.hpp"

#include <algorithm>
#include <cstring>
#include <iostream>

#include "Utils.hpp"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/imgutils.h>
}

VideoSample::VideoSample(const VideoSample& other) :
        pixelFormat{other.pixelFormat},
        width{other.width},
        height{other.height},
        pts{other.pts},
        keyFrame{other.keyFrame},
        pictureType{other.pictureType},
        timebase{other.timebase},
        eof{other.eof} {

    // Calculate how many bytes we need to copy the sample
    int imageSizeInBytes = av_image_get_buffer_size(
        ToAVPixelFormat(pixelFormat),
        width,
        height,
        32
    );

    image = (uint8_t*) av_malloc(imageSizeInBytes * sizeof(uint8_t));
    av_image_fill_arrays(
        data,
        lineSize,
        image,
        ToAVPixelFormat(pixelFormat),
        width,
        height,
        32
    );

    std::memcpy(image, other.image, imageSizeInBytes);
}

VideoSample& VideoSample::operator=(const VideoSample& other) {
    if (this != &other) {
        // Free current image memory
        av_freep(&image);

        // Reallocate and copy
        int imageSizeInBytes = av_image_get_buffer_size(
            ToAVPixelFormat(other.pixelFormat),
            other.width,
            other.height,
            32
        );

        image = (uint8_t*) av_malloc(imageSizeInBytes * sizeof(uint8_t));
        av_image_fill_arrays(
            data,
            lineSize,
            image,
            ToAVPixelFormat(other.pixelFormat),
            other.width,
            other.height,
            32
        );

        std::memcpy(image, other.image, imageSizeInBytes);

        pixelFormat = other.pixelFormat;
        width = other.width;
        height = other.height;
        pts = other.pts;
        keyFrame = other.keyFrame;
        pictureType = other.pictureType;
        timebase = other.timebase;
        eof = other.eof;
    }

    return *this;
}

VideoSample::VideoSample(VideoSample&& other) noexcept :
        image{other.image},
        pixelFormat{other.pixelFormat},
        width{other.width},
        height{other.height},
        pts{other.pts},
        keyFrame{other.keyFrame},
        pictureType{other.pictureType},
        timebase{other.timebase},
        eof{other.eof} {
    std::move(std::begin(other.data), std::end(other.data), std::begin(data));
    std::move(std::begin(other.lineSize), std::end(other.lineSize), std::begin(lineSize));

    other.image = nullptr;
    std::fill(std::begin(other.data), std::end(other.data), nullptr);
    std::fill(std::begin(other.lineSize), std::end(other.lineSize), 0);
    other.pixelFormat = PIXEL_FORMAT_NONE;
    other.width = 0;
    other.height = 0;
    other.pts = 0;
    other.keyFrame = false;
    other.pictureType = PICTURE_TYPE_NONE;
    other.timebase = 0;
    other.eof = false;
}

VideoSample& VideoSample::operator=(VideoSample&& other) noexcept {
    if (this != &other) {
        av_freep(&image);

        std::move(std::begin(other.data), std::end(other.data), std::begin(data));
        std::move(std::begin(other.lineSize), std::end(other.lineSize), std::begin(lineSize));
        image = other.image;
        pixelFormat = other.pixelFormat;
        width = other.width;
        height = other.height;
        pts = other.pts;
        keyFrame = other.keyFrame;
        pictureType = other.pictureType;
        timebase = other.timebase;
        eof = other.eof;

        other.image = nullptr;
        std::fill(std::begin(other.data), std::end(other.data), nullptr);
        std::fill(std::begin(other.lineSize), std::end(other.lineSize), 0);
        other.pixelFormat = PIXEL_FORMAT_NONE;
        other.width = 0;
        other.height = 0;
        other.pts = 0;
        other.keyFrame = false;
        other.pictureType = PICTURE_TYPE_NONE;
        other.timebase = 0;
        other.eof = false;
    }

    return *this;
}



VideoSample::~VideoSample() {
    av_freep(&image);
}
