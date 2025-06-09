#ifndef CLOCK_HPP
#define CLOCK_HPP
#include <iostream>

namespace miniui {

/**
 * Meant to be used as a way to synchronize audio/video. The master (whoever updates the clock) will
 * constantly update the current time of this clock. Any other classes that want to synchronize on
 * the time of the master simply need to get the current time using `GetCurrentTimeMs`.
 *
 * The classic usage is syncing audio and video using audio as the master, since audio timing is
 * typically more reliable/consistent than video timing. For such a case, you'd have your audio pipeline
 * update the value of the current time of the MediaSynchronizer. This typically happens when feeding audio
 * to the device: you update the current time with the PTS of the last audio frame (in milliseconds) that
 * was rendered. Then you would have your video rendering pipeline synchronize with the audio by fetching
 * the latest timestamp from the MediaSynchronizer (using `GetCurrentTimeMs`) and using that as it's reference
 * clock.
 */
class MediaSynchronizer {
    // Timestamp of the latest audio PTS value in milliseconds. This value is set by calling
    // `UpdateTimeMs`.
    long long mCurrentTimeMs{};

    // System time when the MediaSynchronizer was created.
    // Used purely for debugging purposes (to compare how much time has passed since creation of the synchronizer
    // compared to the latest audio PTS value). (std::chrono::steady_clock::now() - mCreatedTimeMs) should be roughly the same as mCurrentTimeMs.
    long long mCreatedTimeMs{ToMilliseconds(std::chrono::steady_clock::now())};

    // System time when the MediaSynchronizer was detached.
    long long mDetachTime{};

    // If the MediaSynchronizer is in a detached state or not.
    bool mDetached{};

public:
    void UpdateTimeMs(const long long ms) {
        if (!mDetachTime) {
            mCurrentTimeMs = ms;
        }
    }

    long long GetCurrentTimeMs() const {
        if (mDetached) {
            const auto now = std::chrono::steady_clock::now();
            // Pick up where the audio left off, but now with the system clock offset
            const auto correctedTime = mCurrentTimeMs + (ToMilliseconds(now) - mDetachTime);
            // std::cout << "Returning detached time!! System time: " << ToMilliseconds(now) - mCreatedTimeMs
            //         << ", last audio pts time: " << mCurrentTimeMs
            //         << ", returning the corrected time: " << correctedTime << std::endl;
            return correctedTime;
        }

        // std::cout << "Returning current time ms (not detached): " << mCurrentTimeMs << std::endl;
        return mCurrentTimeMs;
    }

    /**
     * Called by the master of this synchronizer to signal that the master will no longer
     * update the time of this clock.
     *
     * This is useful when the audio stream doesn't exactly match the video stream (i.e.
     * the audio stream could be much shorter than the video). In this case, if the video
     * rendering is being synced with audio as the master, it will drift apart more and more
     * after the audio stream finishes because the clock would have stopped being updated,
     * resulting in frozen video.
     *
     * Any future calls to `GetCurrentTimeMs()` after calling `Detach` return roughly
     * the system's clock time in ms since this MediaSynchronizer was created.
     *
     * The master MUST call this method when they're done using the synchronizer.
     *
     * After this method is called, calls to `UpdateTimeMs` take no effect.
     */
    void Detach() {
        const auto now = std::chrono::steady_clock::now();
        mDetachTime = ToMilliseconds(now);
        mDetached = true;
    }

    bool IsDetached() const {
        return mDetached;
    }

private:
    static long long ToMilliseconds(const std::chrono::steady_clock::time_point timePoint) {
        return std::chrono::duration_cast<std::chrono::milliseconds>(timePoint.time_since_epoch()).count();
    }
};

}

#endif //CLOCK_HPP
