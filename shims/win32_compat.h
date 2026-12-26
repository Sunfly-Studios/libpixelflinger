#pragma once
#include <stddef.h>
#include <stdint.h>
#include <cutils/log.h>

#ifndef _SSIZE_T_DEFINED
#define _SSIZE_T_DEFINED
typedef ptrdiff_t ssize_t;
#endif

#ifndef GL_API
#define GL_API __declspec(dllexport)
#endif
#ifndef GL_APIENTRY
#define GL_APIENTRY
#endif