#include <iostream>

#include "Utils.hpp"

AVPixelFormat ToAVPixelFormat(PixelFormat pixelFormat) {
    switch (pixelFormat) {
        case PIXEL_FORMAT_NONE:
            return AV_PIX_FMT_NONE;
        case PIXEL_FORMAT_YUV420P:
            return AV_PIX_FMT_YUV420P;
        default:
            std::cerr << "Invalid PixelFormat: " << pixelFormat << std::endl;
            return AV_PIX_FMT_NONE;
    }
}

PixelFormat ToPixelFormat(int pixelFormat) {
    switch (pixelFormat) {
        case AV_PIX_FMT_NONE:
            return PIXEL_FORMAT_NONE;
        case AV_PIX_FMT_YUV420P:
            return PIXEL_FORMAT_YUV420P;
        default:
            std::cerr << "Invalid AVPixelFormat: " << pixelFormat << std::endl;
            return PIXEL_FORMAT_UNKNOWN;
    }
}

PictureType ToPictureType(AVPictureType pictureType) {
    switch (pictureType) {
        case AV_PICTURE_TYPE_NONE: return PICTURE_TYPE_NONE;
        case AV_PICTURE_TYPE_I: return PICTURE_TYPE_I;   ///< Intra
        case AV_PICTURE_TYPE_P: return PICTURE_TYPE_P;   ///< Predicted
        case AV_PICTURE_TYPE_B: return PICTURE_TYPE_B;   ///< Bi-dir predicted
        case AV_PICTURE_TYPE_S: return PICTURE_TYPE_S;   ///< S(GMC)-VOP MPEG-4
        case AV_PICTURE_TYPE_SI: return PICTURE_TYPE_SI;  ///< Switching Intra
        case AV_PICTURE_TYPE_SP: return PICTURE_TYPE_SP;  ///< Switching Predicted
        case AV_PICTURE_TYPE_BI: return PICTURE_TYPE_BI;  ///< BI type
        default:
            std::cerr << "Invalid AVPictureType: " << pictureType << std::endl;
            return PICTURE_TYPE_UNKNOWN;
    }
}
