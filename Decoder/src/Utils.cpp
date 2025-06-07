#include <iostream>

#include "Utils.hpp"

AVPixelFormat ToAVPixelFormat(PixelFormat pixelFormat) {
    switch (pixelFormat) {
        case PIXEL_FORMAT_NONE: return AV_PIX_FMT_NONE;
        case PIXEL_FORMAT_YUV420P: return AV_PIX_FMT_YUV420P;
        default:
            std::cerr << "Invalid PixelFormat: " << pixelFormat << std::endl;
    }
}

PixelFormat ToPixelFormat(int pixelFormat) {
    switch (pixelFormat) {
        case AV_PIX_FMT_NONE: return PIXEL_FORMAT_NONE;
        case AV_PIX_FMT_YUV420P: return PIXEL_FORMAT_YUV420P;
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

AudioFormat ToAudioFormat(int audioFormat) {
    switch (audioFormat) {
        case AV_SAMPLE_FMT_NONE: return AUDIO_FMT_NONE;
        case AV_SAMPLE_FMT_U8: return AUDIO_FMT_U8; ///< unsigned 8 bits
        case AV_SAMPLE_FMT_S16: return AUDIO_FMT_S16; ///< signed 16 bits
        case AV_SAMPLE_FMT_S32: return AUDIO_FMT_S32; ///< signed 32 bits
        case AV_SAMPLE_FMT_FLT: return AUDIO_FMT_FLT; ///< float
        case AV_SAMPLE_FMT_DBL: return AUDIO_FMT_DBL; ///< double
        case AV_SAMPLE_FMT_U8P: return AUDIO_FMT_U8P; ///< unsigned 8 bits, planar
        case AV_SAMPLE_FMT_S16P: return AUDIO_FMT_S16P; ///< signed 16 bits, planar
        case AV_SAMPLE_FMT_S32P: return AUDIO_FMT_S32P; ///< signed 32 bits, planar
        case AV_SAMPLE_FMT_FLTP: return AUDIO_FMT_FLTP; ///< float, planar
        case AV_SAMPLE_FMT_DBLP: return AUDIO_FMT_DBLP; ///< double, planar
        case AV_SAMPLE_FMT_S64: return AUDIO_FMT_S64; ///< signed 64 bits
        case AV_SAMPLE_FMT_S64P: return AUDIO_FMT_S64P; ///< signed 64 bits, planar
        default:
            std::cerr <<  "Invalid AVSampleFormat: " << audioFormat << std::endl;
            return AUDIO_FMT_NONE;
    }
}

AVSampleFormat ToAVSampleFormat(AudioFormat audioFormat) {
    switch (audioFormat) {
         case AUDIO_FMT_NONE: return AV_SAMPLE_FMT_NONE;
         case AUDIO_FMT_U8: return AV_SAMPLE_FMT_U8;
         case AUDIO_FMT_S16: return AV_SAMPLE_FMT_S16;
         case AUDIO_FMT_S32: return AV_SAMPLE_FMT_S32;
         case AUDIO_FMT_FLT: return AV_SAMPLE_FMT_FLT;
         case AUDIO_FMT_DBL: return AV_SAMPLE_FMT_DBL;
         case AUDIO_FMT_U8P: return AV_SAMPLE_FMT_U8P;
         case AUDIO_FMT_S16P: return AV_SAMPLE_FMT_S16P;
         case AUDIO_FMT_S32P: return AV_SAMPLE_FMT_S32P;
         case AUDIO_FMT_FLTP: return AV_SAMPLE_FMT_FLTP;
         case AUDIO_FMT_DBLP: return AV_SAMPLE_FMT_DBLP;
         case AUDIO_FMT_S64: return AV_SAMPLE_FMT_S64;
         case AUDIO_FMT_S64P: return AV_SAMPLE_FMT_S64P;
    }
}
