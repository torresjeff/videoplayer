#ifndef VIDEODECODING_MEMORY_HPP
#define VIDEODECODING_MEMORY_HPP

#include <memory>
extern "C" {
#include <libavutil/avutil.h>
}

template<typename T>
struct AVDeleter {
    void operator()(T* ptr) {
        if (ptr) {
            av_freep(&ptr);
        }
    }
};


template<typename T>
using AVUniquePtr = std::unique_ptr<T, AVDeleter<T>>;

template<typename T>
AVUniquePtr<T> MakeAVUnique(int numBytes) {
    auto buffer = (T*) av_malloc(numBytes * sizeof(T));

    return AVUniquePtr<T>(buffer);
}
#endif //VIDEODECODING_MEMORY_HPP
