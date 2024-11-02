extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/imgutils.h>
#include <libavutil/avutil.h>
#include <libswscale/swscale.h>
}

#include <iostream>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <inputFile>" << std::endl;
        return 1;
    }

    const char* const inputFile = argv[1];

    // Open input file and allocate mFormat context
    AVFormatContext* formatContext = nullptr;
    if (avformat_open_input(&formatContext, inputFile, nullptr, nullptr) < 0) {
        std::cerr << "Could not open input file: " << inputFile << std::endl;
        return 2;
    }

    // Retrieve stream information
    if (avformat_find_stream_info(formatContext, nullptr) < 0) {
        std::cerr << "Could not find stream information" << std::endl;
        return 3;
    }

    // Find video stream
    int videoStreamIndex = -1;
    for (unsigned int i = 0; i < formatContext->nb_streams; ++i) {
        if (formatContext->streams[i]->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
            videoStreamIndex = i;
            break;
        }
    }

    if (videoStreamIndex == -1) {
        std::cerr << "Could not find video stream" << std::endl;
        return 4;
    }

    // Get codec parameters and codec context
    AVCodecParameters* codecParameters = formatContext->streams[videoStreamIndex]->codecpar;
    const AVCodec* codec = avcodec_find_decoder(codecParameters->codec_id);
    // This is the main API interface. Almost all funcitonality related to encoding/decoding will use an AVCodecContext
    AVCodecContext* codecContext = avcodec_alloc_context3(codec);
    avcodec_parameters_to_context(codecContext, codecParameters);

    // Open codec
    if (avcodec_open2(codecContext, codec, nullptr) < 0) {
        std::cerr << "Could not open codec " << codecParameters->codec_id << std::endl;
        return 5;
    }

    // Allocate frame and packet
    // A packet stores compressed data. This is what's passed as input to a decoder. Typically, demuxing produces packets.
    // For video it typically contains one compressed frame. For audio it may contain several compressed frames.
    AVPacket packet;

    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wdeprecated-declarations"
    // ivanyeo: Fix this; av_init_packet is deprecated. Use av_packet_alloc instead.
    av_init_packet(&packet);
    #pragma clang diagnostic pop

    // A frame stores decoded data (i.e. raw audio/video)
    AVFrame* frame = av_frame_alloc();

    // Read (compressed) frames from the video stream
    while (av_read_frame(formatContext, &packet) >= 0) {
        if (packet.stream_index == videoStreamIndex) {
            // Send the packet for decoding. The decoded frames are retrieved by calling `avcodec_receive_frame(...)`
            int result = avcodec_send_packet(codecContext, &packet);
            if (result < 0) {
                std::cerr << "Error sending packet for decoding" << std::endl;
                break;
            }

            while (result >= 0) {
                // Populate `frame` with the decoded frame data
                result = avcodec_receive_frame(codecContext, frame);
                if (result == AVERROR(EAGAIN) || result == AVERROR_EOF) {
                    break;
                } else if (result < 0) {
                    std::cerr << "Error during decoding" << std::endl;
                    break;
                }

                // Print basic frame properties
                std::cout << "Frame " << codecContext->frame_num
                          << " (type=" << av_get_picture_type_char(frame->pict_type)
                          #pragma clang diagnostic push
                          #pragma clang diagnostic ignored "-Wdeprecated-declarations"
                          // ivanyeo: Fix this; It's deprecated. Use frame->flags & AV_FRAME_FLAG_KEY instead
                          << ", size=" << frame->pkt_size
                          #pragma diagnostic pop
                          << " bytes) pts " << frame->pts
                          << " key_frame " << frame->key_frame
                          << std::endl;
            }
        }

        av_packet_unref(&packet);
    }

    // Free allocated resources
    av_frame_free(&frame);
    avcodec_free_context(&codecContext);
    avformat_close_input(&formatContext);

    return 0;
}