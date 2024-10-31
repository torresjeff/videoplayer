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

    av_image_fill_arrays(
            // After av_image_fill_arrays's execution completes, targetFrame->data's pointers will be initialized to point to different parts of the buffer we passed in.
            // How many data pointers will be initialized depends on the pixel format (i.e. how many planes the pixel format requires).
            // In the case of YUV420P pixel format, there are 3 planes (Y, U, and V), so data[0], data[1], and data[2] will be initialized.
            // For example, for a 1920 x 1080 image with YUV420P pixel format:
            // data[0] (Y/luma) = buffer --> data[0] will point to the beginning of `buffer`, where the Y plane's data will be written to when we decode the frames
            //                              and convert them to the YUV420P pixel format.
            // data[1] (U/chroma) = buffer + 1920*1080 --> since Y (luma) has full resolution in YUV420, it will take up an entire 1920*1080 bytes. Then the U plane
            //                                          will start at: buffer + 1920*1080.
            // data[2] (V/chroma) = buffer + 1920*1080 + 1920*1080/4 --> since U (chroma) is subsampled (4:2:0), then the U plane will take up less space than the Y plane.
            //                                  Instead of taking up 1920*1080 bytes, it will take up 1920*1080/4 (a quarter of what luma uses). This is because in a 2x2
            //                                  block of pixels, luma will need information for all 4 pixels (4 bytes of luma information), while chroma will be subsampled
            //                                  and the same value is used for the 4 pixels, so it only needs 1 byte.
            //                                  So in the end, data[2] will point to: buffer + resolution(Y) + resolution(U) = buffer + resolution(Y) + resolution(Y)/4
            targetFrame->data,
            // The linesizes will depend on the pixel format. For example, for a 1920 x 1080 image with YUV420P pixel format:
            // linesize[0] (Y/luma) = 1920 (luma uses full resolution)
            // linesize[1] (U/chroma) = 960 (the chroma samples in YUV420 are grouped in two pixels horizontally, so they'll take up half of 1920)
            // linesize[2] (V/chroma) = 960 (same as the U plane)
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
    while ((ret=av_read_frame(mFormatContext, packet)) >= 0 && mCodecState.load() == RUNNING) {
        if (packet->stream_index == mVideoStreamIndex) {
            ret = avcodec_send_packet(mCodecContext, packet);
            if (ret < 0) {
                throw DecoderException("Error sending packet for decoding!");
            }

            while (ret >= 0 && mCodecState.load() == RUNNING) {
                ret = avcodec_receive_frame(mCodecContext, frame);

                if (ret == AVERROR(EAGAIN)) {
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

                    // If we assign `buffer` (which contains the image in the final pixel format we specified) to videoSample.image directly
                    // instead of allocating new memory to copy the same image, we will keep overwriting the same buffer over and over when
                    // we scale the image (with sws_scale above).
                    // This will cause issues, since the client expects that the image data they receive won't be changing without them knowing.
                    // If we passed the pointer to `buffer` (or targetFrame->data) directly, they could potentially use the data there to render.
                    // If we keep overwriting the same `buffer` as we decode/scale (convert) every frame, then they'll see the image data
                    // changing as fast as we decode, and if they're using that same data to render the frames onto the screen, they'll see
                    // the video rendering as fast as we decode (which is normally faster than real time) instead of as fast as it should
                    // be presented. (This happened to me while working on a VideoRenderer using this Decoder).
                    // TODO: this must be freed. We could do it in the destructor, but then we'd have to create the videoSample on the heap
                    //  so that it doesn't get automatically destructed once we reach the end of the scope. We really just need to transfer
                    //  ownership of the data.
                    videoSample.image = (uint8_t*) av_malloc(numBytes * sizeof(uint8_t));

                    av_image_fill_arrays(
                            videoSample.data,
                            videoSample.lineSize,
                            videoSample.image,
                            // ivanyeo: This seems strange; You have a != check for PIXEL_FORMAT_NONE but still you check for the type
                            // of PIXEL_FORMAT_NONE in the toAVPixelFormat() call?
                            mFormat->pixelFormat != PIXEL_FORMAT_NONE ? toAVPixelFormat(mFormat->pixelFormat) : mCodecContext->pix_fmt,
                            mCodecContext->width,
                            mCodecContext->height,
                            32
                    );
                    // ivanyeo: strange, why are you copying buffer into the videoSample.image here?
                    std::memcpy(videoSample.image, buffer, numBytes * sizeof(uint8_t));

                    videoSample.pixelFormat = toPixelFormat(mFormat->pixelFormat);
                    videoSample.width = frame->width;
                    videoSample.height = frame->height;
                    videoSample.pts = frame->pts;
                    // ivanyeo: this keyFrame is depercated; Use:
                    // bool lIsKeyFrame = (aFrame->flags & AV_FRAME_FLAG_KEY) > 0;
                    #pragma clang diagnostic push
                    #pragma clang diagnostic ignored "-Wdeprecated-declarations"
                    videoSample.keyFrame = frame->key_frame == 1;
                    #pragma clang diagnostic pop
                    videoSample.pictureType = toPictureType(frame->pict_type);
                    videoSample.timebase = av_q2d(mFormatContext->streams[mVideoStreamIndex]->time_base);
                    videoSample.eof = false;
                    mPlaybackCallbacks->onVideoSample(videoSample);
                }

            }
        }
    }

    if (ret == AVERROR_EOF) {
        if (mPlaybackCallbacks != nullptr) {
            VideoSample eof;
            eof.eof = true;
            mPlaybackCallbacks->onVideoSample(eof);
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

    // ivanyeo: I think you forgot a return in the default or to return something here.
    return PIXEL_FORMAT_NONE;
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
