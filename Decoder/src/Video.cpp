#include "Decoder/Video.hpp"

extern "C" {
#include <libavcodec/avcodec.h>
}

void VideoSample::free() {
    av_freep(&image);
    // this->data now points to freed memory.
}


