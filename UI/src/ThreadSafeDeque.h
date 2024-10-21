#ifndef VIDEODECODING_THREADSAFEDEQUE_H
#define VIDEODECODING_THREADSAFEDEQUE_H

#include <deque>
#include <mutex>
#include <condition_variable>
#include <optional>

namespace ui {

template<typename T>
class ThreadSafeDeque {
private:
    std::deque<T> deque;
    mutable std::mutex mutex;

public:
    void push_front(const T& value) {
        std::lock_guard<std::mutex> lock(mutex);
        deque.push_front(value);
    }

    void push_back(const T& value) {
        std::lock_guard<std::mutex> lock(mutex);
        deque.push_back(value);
    }

    std::optional<T> pop_front() {
        std::lock_guard<std::mutex> lock(mutex);
        if (deque.empty()) {
            return std::nullopt;
        }
        T value = deque.front();
        deque.pop_front();
        return value;
    }

    std::optional<T> pop_back() {
        std::lock_guard<std::mutex> lock(mutex);
        if (deque.empty()) {
            return std::nullopt;
        }
        T value = deque.back();
        deque.pop_back();
        return value;
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex);
        return deque.empty();
    }

    size_t size() const {
        std::lock_guard<std::mutex> lock(mutex);
        return deque.size();
    }
};

}

#endif //VIDEODECODING_THREADSAFEDEQUE_H
