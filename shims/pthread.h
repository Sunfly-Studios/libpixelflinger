#pragma once
#include <atomic>
#include <mutex>
#include <stdint.h>

typedef std::mutex pthread_mutex_t;
typedef int pthread_mutexattr_t;
#define PTHREAD_MUTEX_INITIALIZER {}

static inline int pthread_mutex_init(pthread_mutex_t* m, const pthread_mutexattr_t* attr) {
    (void)m;
    (void)attr;
    return 0;
}

static inline int pthread_mutex_destroy(pthread_mutex_t* m) {
    (void)m;
    return 0;
}

static inline int pthread_mutex_lock(pthread_mutex_t* m) {
    m->lock();
    return 0;
}

static inline int pthread_mutex_trylock(pthread_mutex_t* m) {
    return m->try_lock() ? 0 : 16;
}

static inline int pthread_mutex_unlock(pthread_mutex_t* m) {
    m->unlock();
    return 0;
}

typedef std::once_flag pthread_once_t;
#define PTHREAD_ONCE_INIT {}

static inline int pthread_once(pthread_once_t* once, void (*init_routine)(void)) {
    std::call_once(*once, init_routine);
    return 0;
}

typedef uint32_t pthread_key_t;

namespace _win32_tls {
    inline std::atomic<uint32_t> next_key{1};
    inline thread_local void* slots[64] = {};
}

static inline int pthread_key_create(pthread_key_t* key, void (*destructor)(void*)) {
    (void)destructor;
    uint32_t k = _win32_tls::next_key.fetch_add(1);
    if (k >= 64) return -1;
    *key = k;
    return 0;
}

static inline int pthread_key_delete(pthread_key_t key) {
    (void)key;
    return 0;
}

static inline void* pthread_getspecific(pthread_key_t key) {
    return (key < 64) ? _win32_tls::slots[key] : nullptr;
}

static inline int pthread_setspecific(pthread_key_t key, const void* value) {
    if (key >= 64) return -1;
    _win32_tls::slots[key] = const_cast<void*>(value);
    return 0;
}