#pragma once

#if defined(__clang__) || defined(__GNUC__)
#define CC_LIKELY(exp)   (__builtin_expect(!!(exp), 1))
#define CC_UNLIKELY(exp) (__builtin_expect(!!(exp), 0))
#else
#define CC_LIKELY(exp)   (exp)
#define CC_UNLIKELY(exp) (exp)
#endif

#define ANDROID_API