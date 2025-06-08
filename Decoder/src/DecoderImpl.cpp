#include "DecoderImpl.hpp"
#include "Utils.hpp"

extern "C" {
#include <libavutil/imgutils.h>
}

#include <iostream>
#include <string>
#include <thread>


std::unique_ptr<Decoder> CreateDecoder(std::string uri) {
    return std::make_unique<DecoderImpl>(std::move(uri));
}

DecoderImpl::DecoderImpl(std::string uri, std::shared_ptr<IPlaybackCallbacks> callbacks) : mUri(std::move(uri)), mPlaybackCallbacks(std::move(callbacks)) {
    // TODO(Question): Ivan mentioned some of these FFmpeg functions are too expensive. What would be suitable replacements?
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
        if (mFormatContext->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO
            && mVideoStreamIndex == -1) {
            mVideoStreamIndex = i;
        } else if (mFormatContext->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_AUDIO
            && mAudioStreamIndex == -1) {
            mAudioStreamIndex = i;
            std::cout << "Found audio stream index: " << mAudioStreamIndex;
        }
    }

    if (mVideoStreamIndex != -1) {
        mVideoCodec = avcodec_find_decoder(mFormatContext->streams[mVideoStreamIndex]->codecpar->codec_id);
        if (mVideoCodec == nullptr) {
            throw DecoderException("Unsupported video codec!");
        }

        mVideoCodecContext = avcodec_alloc_context3(mVideoCodec);
        ret = avcodec_parameters_to_context(mVideoCodecContext, mFormatContext->streams[mVideoStreamIndex]->codecpar);
        if (ret != 0) {
            throw DecoderException("Could not copy video codec context!");
        }
    }

    if (mAudioStreamIndex != -1) {
        mAudioCodec = avcodec_find_decoder(mFormatContext->streams[mAudioStreamIndex]->codecpar->codec_id);
        if (mAudioCodec == nullptr) {
            throw DecoderException("Unsupported audio codec!");
        }

        mAudioCodecContext = avcodec_alloc_context3(mAudioCodec);
        ret = avcodec_parameters_to_context(mAudioCodecContext, mFormatContext->streams[mAudioStreamIndex]->codecpar);
        if (ret != 0) {
            throw DecoderException("Could not copy audio codec context!");
        }

        // Create the resampling context to return the decoded audio samples in a different format than the original.
        // For example, SDL2 doesn't support planar audio formats, so we can convert the audio to an interleaved format instead.
        mSwrContext = swr_alloc();
        if (mSwrContext == nullptr) {
            throw DecoderException("Could not create resampling context!");
        }
    }

    mCodecState.store(INITIALIZED);
}

DecoderImpl::DecoderImpl(std::string uri) : DecoderImpl(std::move(uri), nullptr) {}

DecoderImpl::~DecoderImpl()  {
    avcodec_free_context(&mAudioCodecContext);
    avcodec_free_context(&mVideoCodecContext);
    avformat_close_input(&mFormatContext);

    if (mSwsContext) {
        sws_freeContext(mSwsContext);
        mSwsContext = nullptr;
    }

    if (mSwrContext) {
        swr_free(&mSwrContext);
        mSwrContext = nullptr;
    }

    if (inChannelLayout) {
        av_channel_layout_uninit(inChannelLayout);
        delete inChannelLayout;
    }
    if (outChannelLayout) {
        av_channel_layout_uninit(outChannelLayout);
        delete outChannelLayout;
    }
}

void DecoderImpl::Configure(Format& format) {
    mSwsContext = sws_getContext(
        mVideoCodecContext->width,
        mVideoCodecContext->height,
        mVideoCodecContext->pix_fmt,
        mVideoCodecContext->width,
        mVideoCodecContext->height,
        format.pixelFormat != PIXEL_FORMAT_NONE ? ToAVPixelFormat(format.pixelFormat) : mVideoCodecContext->pix_fmt,
        SWS_BILINEAR,
        nullptr,
        nullptr,
        nullptr);

    format.fps = av_q2d(mFormatContext->streams[mVideoStreamIndex]->r_frame_rate);
    format.width = mVideoCodecContext->width;
    format.height = mVideoCodecContext->height;

    if (!mFormat.has_value()) {
        mFormat = Format{};
    }
    mFormat.value().pixelFormat = format.pixelFormat;
    mFormat.value().width = format.width;
    mFormat.value().height = format.height;
    mFormat.value().fps = format.fps;

    if (mAudioStreamIndex != -1) {
        inChannelLayout = new AVChannelLayout{};
        av_channel_layout_copy(inChannelLayout, &mAudioCodecContext->ch_layout);
        outChannelLayout = new AVChannelLayout{};
        av_channel_layout_default(outChannelLayout, format.channels);

        auto audioCodecParameters = mFormatContext->streams[mAudioStreamIndex]->codecpar;

        swr_alloc_set_opts2(&mSwrContext,
            outChannelLayout, ToAVSampleFormat(format.audioFormat), format.sampleRate,
            inChannelLayout, (AVSampleFormat) audioCodecParameters->format, audioCodecParameters->sample_rate,
            0, nullptr);

        swr_init(mSwrContext);

        mFormat.value().audioFormat = format.audioFormat;
        mFormat.value().channels = format.channels;
        mFormat.value().sampleRate = format.sampleRate;
    }

    std::cout << "Codec configured with the following values:\n"
                 "    pixelFormat: " << mFormat.value().pixelFormat << ",\n"
                 "    width: " << mFormat.value().width << ",\n"
                 "    height: " << mFormat.value().height << ",\n"
                 "    fps: " << mFormat.value().fps << ",\n";
    mCodecState.store(CONFIGURED);
}

void DecoderImpl::Start() {
    if (mCodecState.load() < CONFIGURED) {
        throw DecoderException("Start called without any configuration. Did you forget to call Configure()?");
    }

    int ret = avcodec_open2(mVideoCodecContext, mVideoCodec, nullptr);
    if (ret != 0) {
        throw DecoderException("Could not open video codec!");
    }

    ret = avcodec_open2(mAudioCodecContext, mAudioCodec, nullptr);
    if (ret != 0) {
        throw DecoderException("Could not open audio codec!");
    }


    AVPacket* packet = av_packet_alloc();
    if (packet == nullptr) {
        throw DecoderException("Could not allocate AVPacket!");
    }

    AVFrame* frame = av_frame_alloc();
    if (frame == nullptr) {
        throw DecoderException("Could not allocate AVFrame!");
    }

    std::thread t{[packet, frame, this]() mutable {
        std::cout << "Launched decoder thread" << std::endl;


        int ret{};

        // TODO: maintaining states is error-prone, easy to forget to update them, especially when you add more methods or when there are multiple
        //  points where you can change the state. Improve this?
        mCodecState.store(RUNNING);
        // The codec state can be changed externally if a client invokes Stop().
        while ((ret=av_read_frame(mFormatContext, packet)) >= 0 && mCodecState.load() == RUNNING) {
            if (packet->stream_index == mVideoStreamIndex) {
                ProcessVideo(packet, frame);
            } else if (packet->stream_index == mAudioStreamIndex) {
                ProcessAudio(packet, frame);
            }

            av_packet_unref(packet);
        }

        if (ret == AVERROR_EOF) {
            if (mPlaybackCallbacks != nullptr) {
                VideoSample eof{};
                eof.eof = true;
                mPlaybackCallbacks->OnVideoSample(std::move(eof));

                AudioSample eofAudio{};
                eofAudio.eof = true;
                mPlaybackCallbacks->OnAudioSample(std::move(eofAudio));
            }

            std::cout << "Finished decoding" << std::endl;

            Stop();
        } else {
            // If it's not EOF, then we had an error.
            mCodecState.store(ERROR);
        }

        av_frame_free(&frame);
        av_packet_free(&packet);
    }};
    // Let this run in the background
    t.detach();

}

VideoSample DecoderImpl::CreateVideoSample(const AVFrame* frame) const {
    AVPixelFormat targetFormat = mFormat->pixelFormat != PIXEL_FORMAT_NONE ? ToAVPixelFormat(mFormat->pixelFormat) : mVideoCodecContext->pix_fmt;

    // Get the number of bytes required to store an image with the target pixel format and resolution
    int imageSizeInBytes = av_image_get_buffer_size(
        targetFormat,
        mVideoCodecContext->width,
        mVideoCodecContext->height,
        32
    );

    VideoSample videoSample{};
    videoSample.pixelFormat = ToPixelFormat(targetFormat);
    videoSample.width = frame->width;
    videoSample.height = frame->height;
    videoSample.pts = frame->pts;
    videoSample.keyFrame = frame->flags & AV_FRAME_FLAG_KEY;
    videoSample.pictureType = ToPictureType(frame->pict_type);
    videoSample.timebase = av_q2d(mFormatContext->streams[mVideoStreamIndex]->time_base);
    videoSample.eof = false;

    videoSample.image = (uint8_t*) av_malloc(imageSizeInBytes * sizeof(uint8_t));

    // TODO: transfer ownership instead of copying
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
        videoSample.data,
        // The linesizes will depend on the pixel format. For example, for a 1920 x 1080 image with YUV420P pixel format:
        // linesize[0] (Y/luma) = 1920 (luma uses full resolution)
        // linesize[1] (U/chroma) = 960 (the chroma samples in YUV420 are grouped in two pixels horizontally, so they'll take up half of 1920)
        // linesize[2] (V/chroma) = 960 (same as the U plane)
        videoSample.lineSize,
        videoSample.image,
        targetFormat,
        mVideoCodecContext->width,
        mVideoCodecContext->height,
        32
    );

    // Convert the image into the format that we previously configured so that clients receive
    // images in whatever format they prefer.
    sws_scale(
        mSwsContext,
        frame->data,
        frame->linesize,
        0,
        mVideoCodecContext->height,
        videoSample.data,
        videoSample.lineSize
    );

    return videoSample;
}

void DecoderImpl::ProcessVideo(AVPacket* packet, AVFrame* frame) const {
    int ret = avcodec_send_packet(mVideoCodecContext, packet);
    if (ret < 0) {
        std::cout << "Error sending packet for decoding! " << av_err2str(ret) << std::endl;
        return;
    }

    while (ret >= 0 && mCodecState.load() == RUNNING) {
        ret = avcodec_receive_frame(mVideoCodecContext, frame);

        if (ret == AVERROR(EAGAIN)) {
            // Not enough data to decode, try again later
            break;
        }
        if (ret < 0) {
            std::cout << "Error while decoding! " << av_err2str(ret) << std::endl;
            break;
        }

        if (mPlaybackCallbacks != nullptr) {
            mPlaybackCallbacks->OnVideoSample(std::move(CreateVideoSample(frame)));
        }

        av_frame_unref(frame);
    }
}

AudioSample DecoderImpl::CreateAudioSample(const AVFrame* frame) const {
    AudioSample audioSample{};
    audioSample.sampleRate = mFormat->sampleRate;
    audioSample.channels = mFormat->channels;
    audioSample.audioFormat = mFormat->audioFormat;
    audioSample.pts = frame->pts;
    audioSample.eof = false;

    int maxOutSamples = av_rescale_rnd(
        swr_get_delay(mSwrContext, frame->sample_rate) + frame->nb_samples,
        mFormat->sampleRate,
        frame->sample_rate,
        AV_ROUND_UP
    );

    // TODO: transfer ownership instead of copying
    int ret = av_samples_alloc_array_and_samples(
        &audioSample.data,
        &audioSample.size,
        mFormat->channels,
        maxOutSamples,
        ToAVSampleFormat(mFormat->audioFormat),
        0
    );
    if (ret < 0) {
        std::cerr << "Error allocating samples array! " << av_err2str(ret) << std::endl;
        return audioSample;
    }

    int outSamples = swr_convert(mSwrContext,
        audioSample.data,
        maxOutSamples,
        frame->data,
        frame->nb_samples
    );

    // There was an error resampling
    if (outSamples < 0) {
        std::cerr << "Error resampling audio!" << std::endl;
    }
    audioSample.samples = outSamples;
    return audioSample;
}

void DecoderImpl::ProcessAudio(AVPacket* packet, AVFrame* frame) const {
    int ret = avcodec_send_packet(mAudioCodecContext, packet);
    if (ret < 0) {
        std::cout << "Error sending audio packet for decoding! " << av_err2str(ret) << std::endl;
        return;
    }

    while (ret >= 0 && mCodecState.load() == RUNNING) {
        ret = avcodec_receive_frame(mAudioCodecContext, frame);

        if (ret == AVERROR(EAGAIN)) {
            // Not enough data to decode, try again later
            break;
        }
        if (ret < 0) {
            std::cout << "Error while decoding! " << av_err2str(ret) << std::endl;
            break;
        }

        if (mPlaybackCallbacks != nullptr) {
            mPlaybackCallbacks->OnAudioSample(std::move(CreateAudioSample(frame)));
        }

        av_frame_unref(frame);
    }
}

void DecoderImpl::Stop() {
    mCodecState.store(STOPPED);
}

void DecoderImpl::SetPlaybackCallbackListener(std::shared_ptr<IPlaybackCallbacks> playbackCallbackHandler) {
    mPlaybackCallbacks = std::move(playbackCallbackHandler);
}
