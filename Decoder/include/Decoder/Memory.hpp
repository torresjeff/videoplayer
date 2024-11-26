#ifndef VIDEODECODING_MEMORY_HPP
#define VIDEODECODING_MEMORY_HPP

extern "C" {
#include <libavutil/avutil.h>
}

#include <memory>
#include <iostream>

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
AVUniquePtr<T> MakeAVUnique(T* t) {
    return AVUniquePtr<T>(t);
}
#endif //VIDEODECODING_MEMORY_HPP
