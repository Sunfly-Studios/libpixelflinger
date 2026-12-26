#pragma once
#include <stdint.h>
#include <intrin.h>

static inline int32_t android_atomic_inc(volatile int32_t* addr) {
    return _InterlockedIncrement((volatile long*)addr) - 1;
}

static inline int32_t android_atomic_dec(volatile int32_t* addr) {
    return _InterlockedDecrement((volatile long*)addr) + 1;
}

static inline int32_t android_atomic_add(int32_t value, volatile int32_t* addr) {
    return _InterlockedExchangeAdd((volatile long*)addr, value);
}

static inline int android_atomic_cmpxchg(int32_t oldval, int32_t newval, volatile int32_t* addr) {
    return _InterlockedCompareExchange((volatile long*)addr, newval, oldval) != oldval;
}