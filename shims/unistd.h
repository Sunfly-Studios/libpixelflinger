#pragma once
#include <io.h>
#include <process.h>
#include <stdint.h>
// declare_win32_sleep_without_windows_h
#ifdef __cplusplus
extern "C" {
#endif
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
#ifdef __cplusplus
}
#endif
// ensure_ssize_t_is_defined
#ifndef _SSIZE_T_DEFINED
typedef ptrdiff_t ssize_t;
#define _SSIZE_T_DEFINED
#endif
// posix_sleep_wrappers
static inline unsigned int sleep(unsigned int seconds) {
    Sleep(seconds * 1000);
    return 0;
}
static inline int usleep(uint32_t usec) {
    Sleep((usec + 999) / 1000);
    return 0;
}
// posix_process_id_wrapper
#ifndef getpid
#define getpid _getpid
#endif