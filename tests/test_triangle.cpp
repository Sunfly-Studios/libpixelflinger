// win32_native_window_bridge_and_gles1_triangle_test
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <system/window.h>
#include <EGL/egl.h>
#include <GLES/gl.h>

// noop_refcount_hooks_for_stack_allocated_objects
static void win32_inc_ref(struct android_native_base_t* base) { (void)base; }
static void win32_dec_ref(struct android_native_base_t* base) { (void)base; }

// win32_dib_backed_native_window
struct Win32NativeWindow : public ANativeWindow {
    HWND hwnd;
    HDC mem_dc;
    HBITMAP dib_bitmap;
    HBITMAP old_bitmap;
    void* dib_bits;
    int width;
    int height;
    int pending_width;
    int pending_height;
    ANativeWindowBuffer buffer;

    // recreate_dib_section_safely_between_frames
    void recreate_dib(int new_w, int new_h) {
        if (new_w <= 0 || new_h <= 0) return;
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

    // record_pending_resize_from_wm_size
    void request_resize(int new_w, int new_h) {
        if (new_w > 0 && new_h > 0) {
            pending_width = new_w;
            pending_height = new_h;
        }
    }

    // initialize_dib_section_and_window_hooks
    Win32NativeWindow(HWND wnd, int w, int h) :
        hwnd(wnd), mem_dc(NULL), dib_bitmap(NULL), old_bitmap(NULL),
        dib_bits(NULL), width(w), height(h), pending_width(w), pending_height(h)
    {
        common.incRef = win32_inc_ref;
        common.decRef = win32_dec_ref;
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

        // create_memory_dc_and_initial_dib
        HDC screen_dc = GetDC(hwnd);
        mem_dc = CreateCompatibleDC(screen_dc);
        ReleaseDC(hwnd, screen_dc);

        // configure_static_buffer_metadata_before_dib_alloc
        buffer.common.incRef = win32_inc_ref;
        buffer.common.decRef = win32_dec_ref;
        buffer.format = HAL_PIXEL_FORMAT_BGRA_8888;
        buffer.usage = 0;
        recreate_dib(w, h);
    }

    // release_gdi_resources_safely
    ~Win32NativeWindow() {
        if (dib_bitmap) {
            SelectObject(mem_dc, old_bitmap);
            DeleteObject(dib_bitmap);
        }
        if (mem_dc) DeleteDC(mem_dc);
    }

    // swap_interval_stub
    static int hook_set_swap_interval(struct ANativeWindow* w, int interval) { (void)w; (void)interval; return 0; }

    // answer_egl_window_dimension_and_format_queries
    static int hook_query(const struct ANativeWindow* w, int what, int* value) {
        const Win32NativeWindow* self = static_cast<const Win32NativeWindow*>(w);
        switch (what) {
            case NATIVE_WINDOW_WIDTH: *value = self->width; return 0;
            case NATIVE_WINDOW_HEIGHT: *value = self->height; return 0;
            case NATIVE_WINDOW_FORMAT: *value = HAL_PIXEL_FORMAT_BGRA_8888; return 0;
            default: *value = 0; return 0;
        }
    }

    // accept_native_window_perform_operations
    static int hook_perform(struct ANativeWindow* w, int operation, ...) { (void)w; (void)operation; return 0; }

    // hand_back_dib_buffer_with_no_fence
    static int hook_dequeue_buffer(struct ANativeWindow* w, struct ANativeWindowBuffer** buf, int* fence_fd) {
        Win32NativeWindow* self = static_cast<Win32NativeWindow*>(w);
        if (self->pending_width != self->width || self->pending_height != self->height) {
            self->recreate_dib(self->pending_width, self->pending_height);
        }
        *buf = &self->buffer;
        if (fence_fd) *fence_fd = -1;
        return 0;
    }

    // blit_dib_section_to_win32_window_on_swap
    static int hook_queue_buffer(struct ANativeWindow* w, struct ANativeWindowBuffer* buf, int fence_fd) {
        (void)buf; (void)fence_fd;
        Win32NativeWindow* self = static_cast<Win32NativeWindow*>(w);
        HDC wnd_dc = GetDC(self->hwnd);
        BitBlt(wnd_dc, 0, 0, self->width, self->height, self->mem_dc, 0, 0, SRCCOPY);
        ReleaseDC(self->hwnd, wnd_dc);
        return 0;
    }

    // cancel_buffer_noop
    static int hook_cancel_buffer(struct ANativeWindow* w, struct ANativeWindowBuffer* buf, int fence_fd) {
        (void)w; (void)buf; (void)fence_fd; return 0;
    }
};

// minimal_win32_window_procedure
static LRESULT CALLBACK win32_wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_SIZE) {
        auto* native_win = reinterpret_cast<Win32NativeWindow*>(GetWindowLongPtrA(hwnd, GWLP_USERDATA));
        if (native_win && wp != SIZE_MINIMIZED) {
            native_win->request_resize(LOWORD(lp), HIWORD(lp));
        }
        return 0;
    }
    if (msg == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

// entry_point_for_gles1_triangle_demo
int main() {
    const int win_w = 640;
    const int win_h = 480;

    // register_and_create_win32_window
    WNDCLASSA wc = {};
    wc.lpfnWndProc = win32_wnd_proc;
    wc.hInstance = GetModuleHandleA(NULL);
    wc.lpszClassName = "PixelFlingerTestWnd";
    RegisterClassA(&wc);

    RECT rc = { 0, 0, win_w, win_h };
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);
    HWND hwnd = CreateWindowA(wc.lpszClassName, "PixelFlinger GLES 1.1", WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, rc.right - rc.left, rc.bottom - rc.top, NULL, NULL, wc.hInstance, NULL);

    // initialize_egl_and_create_window_surface
    Win32NativeWindow native_win(hwnd, win_w, win_h);
    SetWindowLongPtrA(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&native_win));
    EGLDisplay dpy = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    EGLint major = 0, minor = 0;
    eglInitialize(dpy, &major, &minor);

    const EGLint cfg_attribs[] = {
        EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8,
        EGL_NONE
    };
    EGLConfig config = NULL;
    EGLint num_configs = 0;
    eglChooseConfig(dpy, cfg_attribs, &config, 1, &num_configs);

    EGLSurface surface = eglCreateWindowSurface(dpy, config, &native_win, NULL);
    EGLContext ctx = eglCreateContext(dpy, config, EGL_NO_CONTEXT, NULL);
    eglMakeCurrent(dpy, surface, surface, ctx);

    // query_and_print_egl_and_gl_driver_strings
    printf("EGL_VENDOR:    %s\n", eglQueryString(dpy, EGL_VENDOR));
    printf("EGL_VERSION:   %s\n", eglQueryString(dpy, EGL_VERSION));
    printf("GL_VENDOR:     %s\n", reinterpret_cast<const char*>(glGetString(GL_VENDOR)));
    printf("GL_RENDERER:   %s\n", reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
    printf("GL_VERSION:    %s\n", reinterpret_cast<const char*>(glGetString(GL_VERSION)));
    printf("GL_EXTENSIONS: %s\n", reinterpret_cast<const char*>(glGetString(GL_EXTENSIONS)));
    fflush(stdout);

    // vertex_and_color_arrays_for_triangle
    const GLfloat verts[] = { 0.0f, 0.6f, 0.0f,  -0.6f, -0.6f, 0.0f,  0.6f, -0.6f, 0.0f };
    const GLfloat colors[] = { 1.0f, 0.0f, 0.0f, 1.0f,  0.0f, 1.0f, 0.0f, 1.0f,  0.0f, 0.0f, 1.0f, 1.0f };

    // main_message_and_render_loop
    MSG msg = {};
    bool running = true;
    while (running) {
        while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) running = false;
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
        }
        glViewport(0, 0, native_win.width, native_win.height);
        glClearColor(0.1f, 0.12f, 0.18f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_COLOR_ARRAY);
        glVertexPointer(3, GL_FLOAT, 0, verts);
        glColorPointer(4, GL_FLOAT, 0, colors);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        eglSwapBuffers(dpy, surface);
        Sleep(16);
    }

    // cleanup_egl_resources
    eglMakeCurrent(dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    eglDestroyContext(dpy, ctx);
    eglDestroySurface(dpy, surface);
    eglTerminate(dpy);
    return 0;
}