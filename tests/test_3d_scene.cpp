// gles1_3d_lighting_texturing_and_zbuffer_stress_test
#include "win32_egl_window.h"
#include <math.h>
#include <vector>

// perspective_projection_helper_for_gles1
static void set_perspective(float fov_deg, float aspect, float znear, float zfar) {
    float top = znear * tanf(fov_deg * 3.14159265f / 360.0f);
    float right = top * aspect;
    glFrustumf(-right, right, -top, top, znear, zfar);
}

// generate_procedural_checkerboard_texture
static GLuint create_checker_texture() {
    const int tex_size = 64;
    uint8_t pixels[tex_size * tex_size * 4];
    for (int y = 0; y < tex_size; ++y) {
        for (int x = 0; x < tex_size; ++x) {
            bool odd = (((x >> 3) ^ (y >> 3)) & 1) != 0;
            int idx = (y * tex_size + x) * 4;
            pixels[idx + 0] = odd ? 240 : 60;
            pixels[idx + 1] = odd ? 240 : 140;
            pixels[idx + 2] = odd ? 255 : 220;
            pixels[idx + 3] = 255;
        }
    }
    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, tex_size, tex_size, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
    return tex;
}

// draw_textured_lit_unit_cube
static void draw_cube() {
    static const GLfloat pos[] = {
        -1,-1, 1,  1,-1, 1,  1, 1, 1, -1, 1, 1,
         1,-1,-1, -1,-1,-1, -1, 1,-1,  1, 1,-1,
        -1, 1, 1,  1, 1, 1,  1, 1,-1, -1, 1,-1,
        -1,-1,-1,  1,-1,-1,  1,-1, 1, -1,-1, 1,
         1,-1, 1,  1,-1,-1,  1, 1,-1,  1, 1, 1,
        -1,-1,-1, -1,-1, 1, -1, 1, 1, -1, 1,-1
    };
    static const GLfloat nrm[] = {
         0, 0, 1,  0, 0, 1,  0, 0, 1,  0, 0, 1,
         0, 0,-1,  0, 0,-1,  0, 0,-1,  0, 0,-1,
         0, 1, 0,  0, 1, 0,  0, 1, 0,  0, 1, 0,
         0,-1, 0,  0,-1, 0,  0,-1, 0,  0,-1, 0,
         1, 0, 0,  1, 0, 0,  1, 0, 0,  1, 0, 0,
        -1, 0, 0, -1, 0, 0, -1, 0, 0, -1, 0, 0
    };
    static const GLfloat uv[] = {
        0,0, 1,0, 1,1, 0,1,  0,0, 1,0, 1,1, 0,1,
        0,0, 1,0, 1,1, 0,1,  0,0, 1,0, 1,1, 0,1,
        0,0, 1,0, 1,1, 0,1,  0,0, 1,0, 1,1, 0,1
    };
    static const GLushort idx[] = {
         0, 1, 2,  0, 2, 3,   4, 5, 6,  4, 6, 7,
         8, 9,10,  8,10,11,  12,13,14, 12,14,15,
        16,17,18, 16,18,19,  20,21,22, 20,22,23
    };
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_NORMAL_ARRAY);
    glEnableClientState(GL_TEXTURE_COORD_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, pos);
    glNormalPointer(GL_FLOAT, 0, nrm);
    glTexCoordPointer(2, GL_FLOAT, 0, uv);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_SHORT, idx);
    glDisableClientState(GL_TEXTURE_COORD_ARRAY);
}

// draw_faceted_octahedron_model
static void draw_octahedron() {
    static const GLfloat v[6][3] = {
        { 0, 1, 0}, { 0,-1, 0}, { 1, 0, 0}, {-1, 0, 0}, { 0, 0, 1}, { 0, 0,-1}
    };
    static const int f[8][3] = {
        {0,4,2}, {0,2,5}, {0,5,3}, {0,3,4},
        {1,2,4}, {1,5,2}, {1,3,5}, {1,4,3}
    };
    GLfloat pos[24 * 3];
    GLfloat nrm[24 * 3];
    for (int i = 0; i < 8; ++i) {
        const GLfloat* a = v[f[i][0]];
        const GLfloat* b = v[f[i][1]];
        const GLfloat* c = v[f[i][2]];
        float nx = (a[0] + b[0] + c[0]) * 0.57735f;
        float ny = (a[1] + b[1] + c[1]) * 0.57735f;
        float nz = (a[2] + b[2] + c[2]) * 0.57735f;
        for (int k = 0; k < 3; ++k) {
            const GLfloat* p = v[f[i][k]];
            int base = (i * 3 + k) * 3;
            pos[base + 0] = p[0]; pos[base + 1] = p[1]; pos[base + 2] = p[2];
            nrm[base + 0] = nx;   nrm[base + 1] = ny;   nrm[base + 2] = nz;
        }
    }
    glEnableClientState(GL_VERTEX_ARRAY);
    glEnableClientState(GL_NORMAL_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, pos);
    glNormalPointer(GL_FLOAT, 0, nrm);
    glDrawArrays(GL_TRIANGLES, 0, 24);
}

// procedural_smooth_uv_sphere
struct SphereMesh {
    std::vector<GLfloat> pos;
    std::vector<GLushort> idx;
    // build_unit_sphere_vertices_and_indices
    SphereMesh(int stacks, int slices) {
        const float pi = 3.14159265f;
        for (int i = 0; i <= stacks; ++i) {
            float v = float(i) / stacks;
            float phi = v * pi;
            for (int j = 0; j <= slices; ++j) {
                float u = float(j) / slices;
                float theta = u * 2.0f * pi;
                pos.push_back(sinf(phi) * cosf(theta));
                pos.push_back(cosf(phi));
                pos.push_back(sinf(phi) * sinf(theta));
            }
        }
        for (int i = 0; i < stacks; ++i) {
            for (int j = 0; j < slices; ++j) {
                GLushort a = static_cast<GLushort>(i * (slices + 1) + j);
                GLushort b = static_cast<GLushort>(a + slices + 1);
                idx.push_back(a); idx.push_back(b); idx.push_back(a + 1);
                idx.push_back(b); idx.push_back(b + 1); idx.push_back(a + 1);
            }
        }
    }
    // render_smooth_sphere_using_positions_as_normals
    void draw() const {
        glEnableClientState(GL_VERTEX_ARRAY);
        glEnableClientState(GL_NORMAL_ARRAY);
        glVertexPointer(3, GL_FLOAT, 0, pos.data());
        glNormalPointer(GL_FLOAT, 0, pos.data());
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(idx.size()), GL_UNSIGNED_SHORT, idx.data());
    }
};

// entry_point_for_3d_stress_test
int main() {
    Win32EglApp app("PixelFlinger 3D Stress Test", 800, 600, 16);
    app.print_driver_info();

    // configure_gles1_depth_cull_and_shiny_lighting
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_CULL_FACE);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glShadeModel(GL_SMOOTH);

    const GLfloat light_pos[]  = { 4.0f, 6.0f, 5.0f, 1.0f };
    const GLfloat light_amb[]  = { 0.15f, 0.15f, 0.2f, 1.0f };
    const GLfloat light_diff[] = { 0.9f, 0.9f, 0.95f, 1.0f };
    const GLfloat light_spec[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    const GLfloat mat_spec[]   = { 0.9f, 0.9f, 0.9f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_amb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_spec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, mat_spec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 48.0f);

    GLuint checker_tex = create_checker_texture();
    SphereMesh sphere(12, 16);

    // timing_and_fps_tracking
    DWORD last_fps_tick = GetTickCount();
    int frame_count = 0;
    float angle = 0.0f;

    while (app.poll_events()) {
        int w = app.width();
        int h = app.height();
        glViewport(0, 0, w, h);
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        set_perspective(50.0f, float(w) / float(h > 0 ? h : 1), 0.1f, 50.0f);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glTranslatef(0.0f, 0.0f, -7.5f);
        glLightfv(GL_LIGHT0, GL_POSITION, light_pos);

        glClearColor(0.08f, 0.10f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // draw_central_shiny_textured_cube
        glPushMatrix();
        glRotatef(angle, 0.4f, 1.0f, 0.2f);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, checker_tex);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        draw_cube();
        glDisable(GL_TEXTURE_2D);
        glPopMatrix();

        // draw_orbiting_shiny_red_sphere
        glPushMatrix();
        glRotatef(angle * 1.3f, 0.0f, 1.0f, 0.0f);
        glTranslatef(2.6f, 0.4f * sinf(angle * 0.05f), 0.0f);
        glScalef(0.75f, 0.75f, 0.75f);
        glColor4f(0.95f, 0.25f, 0.30f, 1.0f);
        sphere.draw();
        glPopMatrix();

        // draw_orbiting_shiny_gold_octahedron
        glPushMatrix();
        glRotatef(-angle * 1.1f, 0.2f, 1.0f, 0.1f);
        glTranslatef(-2.4f, -0.5f, 0.0f);
        glRotatef(angle * 2.0f, 1.0f, 0.5f, 0.0f);
        glScalef(0.85f, 0.85f, 0.85f);
        glColor4f(0.95f, 0.78f, 0.20f, 1.0f);
        draw_octahedron();
        glPopMatrix();

        app.swap_buffers();
        angle += 1.2f;

        // update_fps_in_window_title_every_half_second
        frame_count++;
        DWORD now = GetTickCount();
        if (now - last_fps_tick >= 500) {
            float fps = frame_count * 1000.0f / float(now - last_fps_tick);
            char title_buf[128];
            snprintf(title_buf, sizeof(title_buf), "PixelFlinger 3D Stress Test | %dx%d | %.1f FPS", w, h, fps);
            SetWindowTextA(app.hwnd, title_buf);
            frame_count = 0;
            last_fps_tick = now;
        }
        Sleep(1);
    }
    return 0;
}