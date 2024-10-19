#include <iostream>
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/imgutils.h>
#include <libavutil/avutil.h>
#include <libswscale/swscale.h>
}

/**
 * This program transmuxes from one container mFormat to another. It only does so for video (no audio).
 */
int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <inputFile> <outputFile>" << std::endl;
        return 1;
    }

    const char* const inputFile = argv[1];
    const char* const outputFile = argv[2];

    // Open input file and allocate mFormat context
    AVFormatContext* inputFormatContext = nullptr;
    if (avformat_open_input(&inputFormatContext, inputFile, nullptr, nullptr) < 0) {
        std::cerr << "Could not open input file: " << inputFile << std::endl;
        return 2;
    }

    // Retrieve stream information
    if (avformat_find_stream_info(inputFormatContext, nullptr) < 0) {
        std::cerr << "Could not find stream information" << std::endl;
        return 3;
    }

    av_dump_format(inputFormatContext, 0, inputFile, 0);

    // Find video stream
    int videoStreamIndex = -1;
    AVStream* inputVideoStream = nullptr;
    for (unsigned int i = 0; i < inputFormatContext->nb_streams; ++i) {
        if (inputFormatContext->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
            videoStreamIndex = i;
            inputVideoStream = inputFormatContext->streams[i];
            break;
        }
    }

    if (videoStreamIndex == -1 || inputVideoStream == nullptr) {
        std::cerr << "Could not find video stream" << std::endl;
        return 4;
    }

    // Get codec parameters and codec context
    AVCodecParameters* decoderParams = inputFormatContext->streams[videoStreamIndex]->codecpar;
    const AVCodec* decoder = avcodec_find_decoder(decoderParams->codec_id);
    AVCodecContext* decoderContext = avcodec_alloc_context3(decoder);
    avcodec_parameters_to_context(decoderContext, decoderParams);

    // Open codec
    if (avcodec_open2(decoderContext, decoder, nullptr) < 0) {
        std::cerr << "Could not open codec " << decoderParams->codec_id << std::endl;
        return 5;
    }

    // Initialize output mFormat context
    AVFormatContext* outputFormatContext = nullptr;
    avformat_alloc_output_context2(&outputFormatContext, nullptr, nullptr, outputFile);
    if (!outputFormatContext) {
        std::cerr << "Could not create output context" << std::endl;
        return 6;
    }

    // Add video stream to output mFormat context
    // TODO: pass in the codec here? Though according to the documentation the codec parameter is unused
    AVStream* outputVideoStream = avformat_new_stream(outputFormatContext, decoder);
    if (!outputVideoStream) {
        std::cerr << "Could not allocate output stream" << std::endl;
        return 7;
    }

    if (avcodec_parameters_from_context(outputVideoStream->codecpar, decoderContext) < 0) {
        std::cerr << "Could not copy codec parameters" << std::endl;
        return 8;
    }


    // Open output file
    if (!(outputFormatContext->oformat->flags & AVFMT_NOFILE)) {
        if (avio_open(&outputFormatContext->pb, outputFile, AVIO_FLAG_WRITE) < 0) {
            std::cerr << "Could not open output file: " << outputFile << std::endl;
            return 9;
        }
    }


    // Find the encoder for output
    std::cout << "outputFormatContext->oformat->video_codec = " << outputFormatContext->oformat->video_codec << std::endl;
    std::cout << "AV_CODEC_ID_H264 = " << AV_CODEC_ID_H264 << std::endl;
    const AVCodec*  encoder = avcodec_find_encoder(outputFormatContext->oformat->video_codec/*AV_CODEC_ID_H264*/);
    if (!encoder) {
        std::cerr << "Could not find encoder for '" << avcodec_get_name(outputFormatContext->oformat->video_codec) << "'" << std::endl;
        return 11;
    }


    // Create encoder context
    AVCodecContext* encoderContext = avcodec_alloc_context3(encoder);
    if (!encoderContext) {
        std::cerr << "Could not allocate video encoder context" << std::endl;
        return 12;
    }

    if (outputFormatContext->flags & AVFMT_GLOBALHEADER) {
        std::cout << "Setting global header" << std::endl;
        encoderContext->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
    }

    av_dump_format(outputFormatContext, 0, outputFile, 1);

    encoderContext->time_base = inputFormatContext->streams[videoStreamIndex]->time_base;
    encoderContext->framerate = decoderContext->framerate;
    encoderContext->width = decoderContext->width;
    encoderContext->height = decoderContext->height;
    encoderContext->pix_fmt = encoder->pix_fmts ? encoder->pix_fmts[0] : decoderContext->pix_fmt;
//    encoderContext->time_base = av_inv_q(decoder_ctx->framerate);
    avcodec_parameters_to_context(encoderContext, decoderParams);

    // Write output file header
    if (avformat_write_header(outputFormatContext, nullptr) < 0) {
        std::cerr << "Error occurred when writing output file header" << std::endl;
        return 10;
    }

    // Open encoder
    if (avcodec_open2(encoderContext, encoder, nullptr) < 0) {
        std::cerr << "Could not open encoder" << std::endl;
        return 13;
    }

    // Allocate frame and packet
    // A packet stores compressed data. This is what's passed as input to a decoder. Typically, demuxing produces packets.
    // For video it typically contains one compressed frame. For audio it may contain several compressed frames.
    AVPacket* packet = av_packet_alloc();
    // A frame stores decoded data (i.e. raw audio/video)
    AVFrame* frame = av_frame_alloc();

    // Read (compressed) frames from the input video stream
    while (av_read_frame(inputFormatContext, packet) >= 0) {
        if (packet->stream_index == videoStreamIndex) {
            /* copy packet */
            packet->pts = av_rescale_q(packet->pts, inputVideoStream->time_base, outputVideoStream->time_base);
            packet->dts = av_rescale_q(packet->dts, inputVideoStream->time_base, outputVideoStream->time_base);
            packet->duration = av_rescale_q(packet->duration, inputVideoStream->time_base, outputVideoStream->time_base);
            packet->pos = -1;

            int result = av_interleaved_write_frame(outputFormatContext, packet);
            if (result < 0) {
                std::cerr << "Error muxing packet" << std::endl;
                break;
            }
        }

        av_packet_unref(packet);
    }
    av_write_trailer(outputFormatContext);

    av_packet_free(&packet);

    // Free allocated resources

    avcodec_free_context(&encoderContext);


    av_frame_free(&frame);
    avcodec_free_context(&decoderContext);
    avformat_close_input(&inputFormatContext);

    return 0;
}