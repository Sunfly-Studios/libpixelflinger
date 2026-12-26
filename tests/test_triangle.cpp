// win32_native_window_bridge_and_gles1_triangle_test
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <system/window.h>
#include <EGL/egl.h>
#include <GLES/gl.h>
#include "win32_egl_window.h"

// entry_point_for_gles1_triangle_demo
int main() {
    Win32EglApp app("PixelFlinger Triangle Test", 800, 600, 16);
    app.print_driver_info();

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
        glViewport(0, 0, app.native_win->width, app.native_win->height);
        glClearColor(0.1f, 0.12f, 0.18f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_COLOR_ARRAY);
        glVertexPointer(3, GL_FLOAT, 0, verts);
        glColorPointer(4, GL_FLOAT, 0, colors);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        app.swap_buffers();
        Sleep(16);
    }
    return 0;
}