#ifndef VIDEODECODING_VIDEO_H
#define VIDEODECODING_VIDEO_H

#include <cstdint>

#define MAX_DATA_POINTERS 8

enum PictureType {
    PICTURE_TYPE_UNKNOWN = -1,
    PICTURE_TYPE_NONE = 0, ///< Undefined
    PICTURE_TYPE_I,     ///< Intra
    PICTURE_TYPE_P,     ///< Predicted
    PICTURE_TYPE_B,     ///< Bi-dir predicted
    PICTURE_TYPE_S,     ///< S(GMC)-VOP MPEG-4
    PICTURE_TYPE_SI,    ///< Switching Intra
    PICTURE_TYPE_SP,    ///< Switching Predicted
    PICTURE_TYPE_BI,    ///< BI type
};

enum PixelFormat {
    PIXEL_FORMAT_UNKNOWN = -2,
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

struct VideoSample final {
    VideoSample() = default;

    /**
     * Avoid copying video samples as this is an expensive operation.
     * @param other video sample to copy.
     */
    VideoSample(const VideoSample& other);
    VideoSample& operator=(const VideoSample& other);

    VideoSample(VideoSample&& videoSample) noexcept;
    VideoSample& operator=(VideoSample&& other) noexcept;

    ~VideoSample();

    /**
     * Pointer to the picture planes (e.g. Y (data[0]), U (data[1]), and V (data[2]) planes for YUV pictures).
     *
     * @attention The data[] pointers can point to the end of image
     * data in order to reverse line order, when used in
     * combination with negative values in the linesize[] array.
     */
    uint8_t* data[MAX_DATA_POINTERS] = {nullptr};

    /**
     * A positive or negative value, which is typically indicating
     * the size in bytes of each picture line, but it can also be:
     * - the negative byte size of lines for vertical flipping
     *   (with data[n] pointing to the end of the data
     * - a positive or negative multiple of the byte size as for accessing
     *   even and odd fields of a frame (possibly flipped)
     *
     * The linesizes should be multiples of the CPUs alignment
     * preference, this is 16 or 32 for modern desktop CPUs.
     * Some code requires such alignment other code can be slower without
     * correct alignment, for yet other it makes no difference.
     *
     * @note The linesize may be larger than the size of usable data -- there
     * may be extra padding present for performance reasons.
     *
     * @attention Line size values can be negative to achieve
     * a vertically inverted iteration over image lines.
     */
    int lineSize[MAX_DATA_POINTERS]{};

    /**
     * The video sample owns the image data and will free it on destruction.
     * Setting the `image` property assumes a transfer of ownership.
     */
    uint8_t* image{nullptr};

    PixelFormat pixelFormat = PIXEL_FORMAT_UNKNOWN;
    int width{};
    int height{};
    int64_t pts{};
    bool keyFrame{};
    PictureType pictureType = PICTURE_TYPE_UNKNOWN;
    double timebase{};
    // If true, this sample indicates that it's the end of the stream
    bool eof{};

    char GetPictureTypeChar() {
        switch (pictureType) {
            case PICTURE_TYPE_I:  return 'I';
            case PICTURE_TYPE_P:  return 'P';
            case PICTURE_TYPE_B:  return 'B';
            case PICTURE_TYPE_S:  return 'S';
            case PICTURE_TYPE_SI: return 'i';
            case PICTURE_TYPE_SP: return 'p';
            case PICTURE_TYPE_BI: return 'b';
            default:              return '?';
        }
    }

};

#endif //VIDEODECODING_VIDEO_H
