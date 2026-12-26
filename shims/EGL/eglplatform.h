#pragma once
#include <KHR/khrplatform.h>
#include <stdint.h>
// export_egl_api_symbols
#ifndef EGLAPI
#define EGLAPI __declspec(dllexport)
#endif
#ifndef EGLAPIENTRY
#define EGLAPIENTRY
#endif
#define EGLAPIENTRYP EGLAPIENTRY*
// forward_declare_android_native_window
struct ANativeWindow;
// android_native_pixmap_descriptor
struct egl_native_pixmap_t {
    int32_t version;
    int32_t width;
    int32_t height;
    int32_t stride;
    uint8_t* data;
    uint8_t format;
    uint8_t rf[3];
    uint32_t reserved[4];
};
// egl_native_handle_typedefs
typedef void* EGLNativeDisplayType;
typedef struct ANativeWindow* EGLNativeWindowType;
typedef struct egl_native_pixmap_t* EGLNativePixmapType;
// legacy_egl_native_aliases
typedef EGLNativeDisplayType NativeDisplayType;
typedef EGLNativeWindowType NativeWindowType;
typedef EGLNativePixmapType NativePixmapType;
typedef khronos_int32_t EGLint;