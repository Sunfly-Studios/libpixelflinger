#pragma once
#ifdef _WIN32

#include <windows.h>
#include <system/window.h>

struct Win32HwndNativeWindow : public ANativeWindow {
    volatile LONG ref_count;
    HWND hwnd;
    HDC mem_dc;
    HBITMAP dib_bitmap;
    HBITMAP old_bitmap;
    void* dib_bits;
    int width;
    int height;
    ANativeWindowBuffer buffer;

    static void hook_inc_ref(struct android_native_base_t* base) {
        auto* self = reinterpret_cast<Win32HwndNativeWindow*>(base);
        InterlockedIncrement(&self->ref_count);
    }

    static void hook_dec_ref(struct android_native_base_t* base) {
        auto* self = reinterpret_cast<Win32HwndNativeWindow*>(base);
        if (InterlockedDecrement(&self->ref_count) == 0) {
            delete self;
        }
    }

    static void hook_buf_noop_ref(struct android_native_base_t* base) { (void)base; }

    void recreate_dib(int new_w, int new_h) {
        if (new_w <= 0) new_w = 1;
        if (new_h <= 0) new_h = 1;
        if (dib_bitmap) {
            SelectObject(mem_dc, old_bitmap);
            DeleteObject(dib_bitmap);
            dib_bitmap = NULL;
            dib_bits = NULL;
        }
        width = new_w;
        height = new_h;
        HDC screen_dc = GetDC(hwnd);
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = width;
        bmi.bmiHeader.biHeight = -height;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        dib_bitmap = CreateDIBSection(screen_dc, &bmi, DIB_RGB_COLORS, &dib_bits, NULL, 0);
        old_bitmap = static_cast<HBITMAP>(SelectObject(mem_dc, dib_bitmap));
        ReleaseDC(hwnd, screen_dc);
        buffer.width = width;
        buffer.height = height;
        buffer.stride = width;
        buffer.handle = reinterpret_cast<buffer_handle_t>(dib_bits);
    }

    explicit Win32HwndNativeWindow(HWND wnd) :
        ref_count(0), hwnd(wnd), mem_dc(NULL), dib_bitmap(NULL), old_bitmap(NULL),
        dib_bits(NULL), width(1), height(1)
    {
        RECT rc = {};
        GetClientRect(hwnd, &rc);
        int w = rc.right - rc.left;
        int h = rc.bottom - rc.top;

        common.magic = ANDROID_NATIVE_WINDOW_MAGIC;
        common.incRef = hook_inc_ref;
        common.decRef = hook_dec_ref;
        setSwapInterval = hook_set_swap_interval;
        dequeueBuffer_DEPRECATED = NULL;
        lockBuffer_DEPRECATED = NULL;
        queueBuffer_DEPRECATED = NULL;
        cancelBuffer_DEPRECATED = NULL;
        query = hook_query;
        perform = hook_perform;
        dequeueBuffer = hook_dequeue_buffer;
        queueBuffer = hook_queue_buffer;
        cancelBuffer = hook_cancel_buffer;

        HDC screen_dc = GetDC(hwnd);
        mem_dc = CreateCompatibleDC(screen_dc);
        ReleaseDC(hwnd, screen_dc);

        buffer.common.incRef = hook_buf_noop_ref;
        buffer.common.decRef = hook_buf_noop_ref;
        buffer.format = HAL_PIXEL_FORMAT_BGRA_8888;
        buffer.usage = 0;
        recreate_dib(w, h);
    }

    ~Win32HwndNativeWindow() {
        if (dib_bitmap) {
            SelectObject(mem_dc, old_bitmap);
            DeleteObject(dib_bitmap);
        }
        if (mem_dc) DeleteDC(mem_dc);
    }

    static int hook_set_swap_interval(struct ANativeWindow* w, int interval) { (void)w; (void)interval; return 0; }

    static int hook_query(const struct ANativeWindow* w, int what, int* value) {
        const auto* self = static_cast<const Win32HwndNativeWindow*>(w);
        switch (what) {
            case NATIVE_WINDOW_WIDTH: *value = self->width; return 0;
            case NATIVE_WINDOW_HEIGHT: *value = self->height; return 0;
            case NATIVE_WINDOW_FORMAT: *value = HAL_PIXEL_FORMAT_BGRA_8888; return 0;
            default: *value = 0; return 0;
        }
    }

    static int hook_perform(struct ANativeWindow* w, int operation, ...) { (void)w; (void)operation; return 0; }

    static int hook_dequeue_buffer(struct ANativeWindow* w, struct ANativeWindowBuffer** buf, int* fence_fd) {
        auto* self = static_cast<Win32HwndNativeWindow*>(w);
        RECT rc = {};
        if (GetClientRect(self->hwnd, &rc)) {
            int cw = rc.right - rc.left;
            int ch = rc.bottom - rc.top;
            if (cw > 0 && ch > 0 && (cw != self->width || ch != self->height)) {
                self->recreate_dib(cw, ch);
            }
        }
        *buf = &self->buffer;
        if (fence_fd) *fence_fd = -1;
        return 0;
    }

    static int hook_queue_buffer(struct ANativeWindow* w, struct ANativeWindowBuffer* buf, int fence_fd) {
        (void)buf; (void)fence_fd;
        auto* self = static_cast<Win32HwndNativeWindow*>(w);
        HDC wnd_dc = GetDC(self->hwnd);
        BitBlt(wnd_dc, 0, 0, self->width, self->height, self->mem_dc, 0, 0, SRCCOPY);
        ReleaseDC(self->hwnd, wnd_dc);
        return 0;
    }

    static int hook_cancel_buffer(struct ANativeWindow* w, struct ANativeWindowBuffer* buf, int fence_fd) {
        (void)w; (void)buf; (void)fence_fd; return 0;
    }
};

#endif // _WIN32
