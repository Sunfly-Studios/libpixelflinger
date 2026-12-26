#pragma once
#include <chrono>
#include <condition_variable>
#include <cutils/Errors.h>
#include <mutex>
#include <stdint.h>
namespace android {
// minimal_status_type_alias
typedef int32_t status_t;
typedef int64_t nsecs_t;
// mutex_wrapper_shim
class Mutex {
public:
    enum {
        PRIVATE = 0,
        SHARED = 1
    };
    Mutex() = default;
    explicit Mutex(const char* name) { (void)name; }
    explicit Mutex(int type, const char* name = nullptr) { (void)type; (void)name; }
    ~Mutex() = default;
    status_t lock() {
        mMutex.lock();
        return 0;
    }
    void unlock() {
        mMutex.unlock();
    }
    status_t tryLock() {
        return mMutex.try_lock() ? 0 : -16;
    }
    // scoped_autolock_helper
    class Autolock {
    public:
        inline explicit Autolock(Mutex& mutex) : mLock(mutex) { mLock.lock(); }
        inline explicit Autolock(Mutex* mutex) : mLock(*mutex) { mLock.lock(); }
        inline ~Autolock() { mLock.unlock(); }
    private:
        Mutex& mLock;
    };
private:
    friend class Condition;
    Mutex(const Mutex&) = delete;
    Mutex& operator=(const Mutex&) = delete;
    std::mutex mMutex;
};
// automutex_convenience_alias
typedef Mutex::Autolock AutoMutex;
// condition_variable_wrapper_shim
class Condition {
public:
    enum {
        PRIVATE = 0,
        SHARED = 1
    };
    Condition() = default;
    explicit Condition(int type) { (void)type; }
    ~Condition() = default;
    status_t wait(Mutex& mutex) {
        std::unique_lock<std::mutex> lock(mutex.mMutex, std::adopt_lock);
        mCond.wait(lock);
        lock.release();
        return 0;
    }
    status_t waitRelative(Mutex& mutex, nsecs_t reltime) {
        std::unique_lock<std::mutex> lock(mutex.mMutex, std::adopt_lock);
        auto status = mCond.wait_for(lock, std::chrono::nanoseconds(reltime));
        lock.release();
        return (status == std::cv_status::timeout) ? -110 : 0;
    }
    void signal() {
        mCond.notify_one();
    }
    void broadcast() {
        mCond.notify_all();
    }
private:
    std::condition_variable mCond;
};
} // namespace_android