#include <iostream>
#include <string>
#include <utility>

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/imgutils.h>
#include <libavutil/avutil.h>
#include <libswscale/swscale.h>
}

#include "Decoder/Decoder.h"
#include "Decoder/Format.h"
#include "Decoder/IPlaybackCallbacks.h"
#include "Decoder/Video.h"

AVPixelFormat toAVPixelFormat(PixelFormat pixelFormat);
PixelFormat toPixelFormat(int pixelFormat);
PictureType toPictureType(AVPictureType pictureType);

Decoder::Decoder(std::string uri, std::shared_ptr<IPlaybackCallbacks> callbacks) : mUri(std::move(uri)), mPlaybackCallbacks(std::move(callbacks)) {
    int ret = 0;
    ret = avformat_open_input(&mFormatContext, mUri.c_str(), nullptr, nullptr);
    if (ret < 0) {
        throw DecoderException("Could not open file: " + mUri);
    }

    ret = avformat_find_stream_info(mFormatContext, nullptr);
    if (ret < 0) {
        throw DecoderException("Could not find stream information: " + mUri);
    }

    av_dump_format(mFormatContext, 0, mUri.c_str(), 0);

    for (int i = 0; i < mFormatContext->nb_streams; i++) {
        if (mFormatContext->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
            mVideoStreamIndex = i;
            break;
        }
    }

    if (mVideoStreamIndex == -1) {
        throw DecoderException("Could not find video stream");
    }

    mCodec = avcodec_find_decoder(mFormatContext->streams[mVideoStreamIndex]->codecpar->codec_id);
    if (mCodec == nullptr) {
        throw DecoderException("Unsupported codec!");
    }

    mCodecContext = avcodec_alloc_context3(mCodec);
    ret = avcodec_parameters_to_context(mCodecContext, mFormatContext->streams[mVideoStreamIndex]->codecpar);
    if (ret != 0) {
        throw DecoderException("Could not copy codec context!");
    }

    mCodecState.store(INITIALIZED);
}

Decoder::Decoder(std::string uri) : Decoder(std::move(uri), nullptr) {}

Decoder::~Decoder() {
    avcodec_free_context(&mCodecContext);
    avformat_close_input(&mFormatContext);
}

void Decoder::Configure(Format& format) {
    mSwsContext = sws_getContext(
            mCodecContext->width,
            mCodecContext->height,
            mCodecContext->pix_fmt,
            mCodecContext->width,
            mCodecContext->height,
            format.pixelFormat != PIXEL_FORMAT_NONE ? toAVPixelFormat(format.pixelFormat) : mCodecContext->pix_fmt,
            SWS_BILINEAR,
            nullptr,
            nullptr,
            nullptr);

    format.fps = av_q2d(mFormatContext->streams[mVideoStreamIndex]->r_frame_rate);
    format.width = mCodecContext->width;
    format.height = mCodecContext->height;

    if (mFormat == nullptr) {
        mFormat = new Format;
    }
    *mFormat = format;

    mCodecState.store(CONFIGURED);
}

void Decoder::Start() {
    if (mCodecState.load() < CONFIGURED) {
        throw DecoderException("Start called without any configuration. Did you forget to call Configure()?");
    }

    int ret = avcodec_open2(mCodecContext, mCodec, nullptr);
    if (ret != 0) {
        throw DecoderException("Could not open codec!");
    }

    AVPacket* packet = av_packet_alloc();
    if (packet == nullptr) {
        throw DecoderException("Could not allocate AVPacket!");
    }

    AVFrame* frame = av_frame_alloc();
    if (frame == nullptr) {
        throw DecoderException("Could not allocate AVFrame!");
    }

    // Get the number of bytes required to store an image with the specified pixel format and resolution
    int numBytes = av_image_get_buffer_size(
            mFormat->pixelFormat != PIXEL_FORMAT_NONE ? toAVPixelFormat(mFormat->pixelFormat) : mCodecContext->pix_fmt,
            mCodecContext->width,
            mCodecContext->height,
            32
    );
    uint8_t* buffer = (uint8_t*) av_malloc(numBytes * sizeof(uint8_t));

    // This will contain the frame in the final format that the user requested for. For example, if the client specified YUV420P when calling
    // configure, then we will convert from whichever color the source video is to YUV420P before sending the decoded frame to the client.
    AVFrame* targetFrame = av_frame_alloc();
    if (targetFrame == nullptr) {
        throw DecoderException("Could not allocate target AVFrame!");
    }

    // TODO: not sure I understand this!!
    av_image_fill_arrays(
            targetFrame->data,
            targetFrame->linesize,
            buffer,
            mFormat->pixelFormat != PIXEL_FORMAT_NONE ? toAVPixelFormat(mFormat->pixelFormat) : mCodecContext->pix_fmt,
            mCodecContext->width,
            mCodecContext->height,
            32
    );

    // TODO: maintaining states is error-prone, easy to forget to update them, especially when you add more methods or when there are multiple
    //  points where you can change the state. Improve this?
    mCodecState.store(RUNNING);
    // The codec state can be changed externally if a client invokes Stop().
    while (av_read_frame(mFormatContext, packet) >= 0 && mCodecState.load() == RUNNING) {
        if (packet->stream_index == mVideoStreamIndex) {
            ret = avcodec_send_packet(mCodecContext, packet);
            if (ret < 0) {
                throw DecoderException("Error sending packet for decoding!");
            }

            while (ret >= 0 && mCodecState.load() == RUNNING) {
                ret = avcodec_receive_frame(mCodecContext, frame);

                if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) {
                    break;
                } else if (ret < 0) {
                    throw DecoderException("Error while decoding!");
                }

                // Convert the image into the format that we previously configured so that clients receive
                // images in whatever format they prefer.
                sws_scale(
                        mSwsContext,
                        (uint8_t  const * const *)frame->data,
                        frame->linesize,
                        0,
                        mCodecContext->height,
                        targetFrame->data,
                        targetFrame->linesize
                );

                if (mPlaybackCallbacks != nullptr) {
                    VideoSample videoSample;
                    // TODO: what will happen to data? Is it freed by ffmpeg? We could still be pointing to it in the consumer side.
                    //  Probably have to copy the entire data.
                    std::memcpy(videoSample.data, targetFrame->data, sizeof(videoSample.data));
                    std::memcpy(videoSample.lineSize, targetFrame->linesize, sizeof(videoSample.lineSize));
                    videoSample.pixelFormat = toPixelFormat(targetFrame->format);
                    videoSample.width = frame->width;
                    videoSample.height = frame->height;
                    videoSample.pts = frame->pts;
                    videoSample.keyFrame = frame->key_frame == 1;
                    videoSample.pictureType = toPictureType(frame->pict_type);
                    mPlaybackCallbacks->onVideoSample(videoSample);
                }

            }
        }
    }

    std::cout << "Finished decoding" << std::endl;

    Stop();

    av_freep(&buffer);
    av_frame_free(&targetFrame);
    av_frame_free(&frame);
    av_packet_free(&packet);
}

void Decoder::Stop() {
    mCodecState.store(STOPPED);
}

void Decoder::SetPlaybackCallbackListener(std::shared_ptr<IPlaybackCallbacks> playbackCallbackHandler) {
    mPlaybackCallbacks = std::move(playbackCallbackHandler);
}

AVPixelFormat toAVPixelFormat(PixelFormat pixelFormat) {
    switch (pixelFormat) {
        case PIXEL_FORMAT_NONE:
            return AV_PIX_FMT_NONE;
        case PIXEL_FORMAT_YUV420P:
            return AV_PIX_FMT_YUV420P;
        default:
            std::cerr << "Invalid PixelFormat" << std::endl;
    }
}

PixelFormat toPixelFormat(int pixelFormat) {
    switch (pixelFormat) {
        case AV_PIX_FMT_NONE:
            return PIXEL_FORMAT_NONE;
        case AV_PIX_FMT_YUV420P:
            return PIXEL_FORMAT_YUV420P;
        default:
            std::cerr << "Invalid AVPixelFormat" << std::endl;
    }
}

PictureType toPictureType(AVPictureType pictureType) {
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
            std::cerr << "Invalid AVPictureType" << std::endl;
    }
}
