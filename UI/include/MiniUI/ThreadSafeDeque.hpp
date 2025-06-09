#ifndef VIDEODECODING_MINIUI_H
#define VIDEODECODING_MINIUI_H

#include <deque>
#include <mutex>
#include <optional>

namespace miniui {

template<typename T>
class ThreadSafeDeque {
    std::deque<T> deque;
    mutable std::mutex mutex;
    std::condition_variable notFullCv;
    std::condition_variable notEmptyCv;
    size_t maxCapacity;

    static constexpr size_t DEFAULT_MAX_CAPACITY = 20;

public:
    ThreadSafeDeque() : maxCapacity(DEFAULT_MAX_CAPACITY) {}
    explicit ThreadSafeDeque(const size_t maxCapacity) : maxCapacity(maxCapacity) {}

    bool try_push_front(const T& value) {
        std::lock_guard<std::mutex> lock(mutex);
        if (deque.size() < maxCapacity) {
            deque.push_front(value);
            notEmptyCv.notify_one();
            return true;
        }
        return false;
    }

    bool try_push_front(T&& value) {
        std::lock_guard<std::mutex> lock(mutex);
        if (deque.size() < maxCapacity) {
            deque.push_front(std::move(value));
            notEmptyCv.notify_one();
            return true;
        }
        return false;
    }

    bool try_push_back(const T& value) {
        std::lock_guard<std::mutex> lock(mutex);
        if (deque.size() < maxCapacity) {
            deque.push_back(value);
            notEmptyCv.notify_one();
            return true;
        }
        return false;
    }

    bool try_push_back(T&& value) {
        std::lock_guard<std::mutex> lock(mutex);
        if (deque.size() < maxCapacity) {
            deque.push_back(std::move(value));
            notEmptyCv.notify_one();
            return true;
        }
        return false;
    }

    /**
     * Blocks if the deque has reached maximum capacity.
     * @param value the value to push into the deque.
     */
    void push_back(const T& value) {
        std::unique_lock<std::mutex> lock(mutex); // Note: unique_lock instead of lock_guard
        notFullCv.wait(lock, [this] { return deque.size() < maxCapacity; });

        deque.push_back(value);

        notEmptyCv.notify_one();
    }

    /**
     * Blocks if the deque has reached maximum capacity.
     * @param value the value to push into the deque.
     */
    void push_back(T&& value) {
        std::unique_lock<std::mutex> lock(mutex); // Note: unique_lock instead of lock_guard
        notFullCv.wait(lock, [this] { return deque.size() < maxCapacity; });

        deque.push_back(std::move(value));

        notEmptyCv.notify_one();
    }

    std::optional<T> try_pop_front() {
        std::lock_guard<std::mutex> lock(mutex);
        if (deque.empty()) {
            return std::nullopt;
        }
        T value = std::move(deque.front());
        deque.pop_front();
        notFullCv.notify_one();
        return std::move(value);
    }

    /**
     * This method will block if the underlying deque is empty.
     * @return The value at the front of the deque.
     */
    T pop_front() {
        std::unique_lock<std::mutex> lock(mutex);  // Note: unique_lock instead of lock_guard
        notEmptyCv.wait(lock, [this]{ return !deque.empty(); });

        T value = std::move(deque.front());
        deque.pop_front();

        notFullCv.notify_one();
        return std::move(value);
    }

    std::optional<T> try_pop_back() {
        std::lock_guard<std::mutex> lock(mutex);
        if (deque.empty()) {
            return std::nullopt;
        }
        T value = std::move(deque.back());
        deque.pop_back();
        notFullCv.notify_one();
        return std::move(value);
    }

    /**
     * This method will block if the underlying deque is empty.
     * @return The value at the front of the deque.
     */
    T pop_back() {
        std::unique_lock<std::mutex> lock(mutex);
        notEmptyCv.wait(lock, [this]{ return !deque.empty(); });

        T value = std::move(deque.back());
        deque.pop_back();

        notFullCv.notify_one();
        return std::move(value);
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
