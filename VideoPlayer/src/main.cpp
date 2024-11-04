#include "VideoPlayerApp.hpp"

#include <iostream>

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <path_to_video_file>" << std::endl;
        return -1;
    }

    std::string videoUri = argv[1];

    VideoPlayerApp playerApp;
    playerApp.Play(videoUri);

    return 0;
}
