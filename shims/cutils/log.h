#pragma once
#include <stdio.h>
#include <stdlib.h>

#ifndef LOG_TAG
#define LOG_TAG "PixelFlinger"
#endif

#define ALOGV(...) ((void)0)
#define ALOGD(...) ((void)0)
#define ALOGI(...) fprintf(stdout, "[I/" LOG_TAG "] " __VA_ARGS__), fprintf(stdout, "\n")
#define ALOGW(...) fprintf(stderr, "[W/" LOG_TAG "] " __VA_ARGS__), fprintf(stderr, "\n")
#define ALOGE(...) fprintf(stderr, "[E/" LOG_TAG "] " __VA_ARGS__), fprintf(stderr, "\n")

#define ALOGV_IF(cond, ...) do { if (cond) { ALOGV(__VA_ARGS__); } } while (0)
#define ALOGD_IF(cond, ...) do { if (cond) { ALOGD(__VA_ARGS__); } } while (0)
#define ALOGI_IF(cond, ...) do { if (cond) { ALOGI(__VA_ARGS__); } } while (0)
#define ALOGW_IF(cond, ...) do { if (cond) { ALOGW(__VA_ARGS__); } } while (0)
#define ALOGE_IF(cond, ...) do { if (cond) { ALOGE(__VA_ARGS__); } } while (0)

#define LOG_ALWAYS_FATAL(...) do { ALOGE(__VA_ARGS__); abort(); } while (0)
#define LOG_ALWAYS_FATAL_IF(cond, ...) do { if (cond) { LOG_ALWAYS_FATAL(__VA_ARGS__); } } while (0)
#define LOG_FATAL_IF(cond, ...) LOG_ALWAYS_FATAL_IF(cond, __VA_ARGS__)
