#ifndef VIDEODECODING_THREADSAFEDEQUE_H
#define VIDEODECODING_THREADSAFEDEQUE_H

#include <deque>
#include <mutex>
#include <optional>

namespace ui {

template<typename T>
class ThreadSafeDeque {
    std::deque<T> deque;
    mutable std::mutex mutex;
    std::condition_variable cv;

public:
    void push_front(const T& value) {
        {
            std::lock_guard<std::mutex> lock(mutex);
            deque.push_front(value);
        } // `lock` unlocks here
        cv.notify_one();
    }

    void push_front(T&& value) {
        {
            std::lock_guard<std::mutex> lock(mutex);
            deque.push_front(std::move(value));
        }
        cv.notify_one();
    }

    void push_back(const T& value) {
        {
            std::lock_guard<std::mutex> lock(mutex);
            deque.push_back(value);
        }
        cv.notify_one();
    }

    void push_back(T&& value) {
        {
            std::lock_guard<std::mutex> lock(mutex);
            deque.push_back(std::move(value));
        }
        cv.notify_one();
    }

    std::optional<T> pop_front() {
        std::lock_guard<std::mutex> lock(mutex);
        if (deque.empty()) {
            return std::nullopt;
        }
        T value = std::move(deque.front());
        deque.pop_front();
        return std::move(value);
    }

    T pop_front_block() {
        std::unique_lock<std::mutex> lock(mutex);  // Note: unique_lock instead of lock_guard
        cv.wait(lock, [this]{ return !deque.empty(); });

        T value = std::move(deque.front());
        deque.pop_front();
        return value;
    }

    std::optional<T> pop_back() {
        std::lock_guard<std::mutex> lock(mutex);
        if (deque.empty()) {
            return std::nullopt;
        }
        T value = std::move(deque.back());
        deque.pop_back();
        return std::move(value);
    }

    T pop_back_block() {
        std::unique_lock<std::mutex> lock(mutex);
        cv.wait(lock, [this]{ return !deque.empty(); });

        T value = std::move(deque.back());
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
