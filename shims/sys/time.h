#pragma once
#include <stdint.h>
#include <time.h>

#ifdef __cplusplus
#include <chrono>
#endif

#ifndef _TIMEVAL_DEFINED
#define _TIMEVAL_DEFINED
struct timeval {
    long tv_sec;
    long tv_usec;
};
#endif

struct timezone {
    int tz_minuteswest;
    int tz_dsttime;
};

static inline int gettimeofday(struct timeval* tv, struct timezone* tz) {
    (void)tz;
    if (tv) {
#ifdef __cplusplus
        auto now = std::chrono::system_clock::now().time_since_epoch();
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(now).count();
        tv->tv_sec = static_cast<long>(us / 1000000);
        tv->tv_usec = static_cast<long>(us % 1000000);
#else
        tv->tv_sec = (long)time(NULL);
        tv->tv_usec = 0;
#endif
    }
    return 0;
}