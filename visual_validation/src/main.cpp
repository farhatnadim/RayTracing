// Visual validation for the Ray Tracing in One Weekend setup.
//
// Renders an interactive 3D scene that mirrors the ray tracer's geometry:
//   - the camera origin at (0, 0, 0)
//   - the viewport rectangle at z = -focal_length
//   - the sphere at (0, 0, -1) with radius 0.5
//   - a grid of sample rays from the camera through viewport pixels,
//     colored red if hit_sphere returns true, blue if not
//   - the tangent cone from the camera to the sphere, with its
//     cross-section drawn on the viewport plane (the projected disc)
//
// Controls:
//   left-mouse drag    orbit the view
//   scroll             zoom in / out
//   1                  toggle axes
//   2                  toggle camera marker
//   3                  toggle viewport rectangle
//   4                  toggle sphere wireframe
//   5                  toggle tangent cone + projected disc
//   6                  toggle sample rays
//   R                  reset the orbit camera
//   ESC                quit

#if defined(__APPLE__)
    #define GLFW_INCLUDE_NONE
    #include <GLFW/glfw3.h>
    #include <OpenGL/gl3.h>
#else
    #include <GL/glew.h>
    #include <GLFW/glfw3.h>
#endif

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

// ---------- Scene parameters (mirroring the ray tracer) ----------
constexpr float SPHERE_CX  = 0.0f, SPHERE_CY = 0.0f, SPHERE_CZ = -1.0f;
constexpr float SPHERE_R   = 0.5f;
constexpr float FOCAL      = 1.0f;
constexpr float VIEWPORT_H = 2.0f;
constexpr float ASPECT     = 16.0f / 9.0f;
constexpr float VIEWPORT_W = VIEWPORT_H * ASPECT;

// ---------- Hit test, byte-for-byte the same as color.h::hit_sphere ----------
static bool hit_sphere(glm::vec3 center, float radius, glm::vec3 origin, glm::vec3 dir) {
    glm::vec3 oc = center - origin;
    float a = glm::dot(dir, dir);
    float b = 2.0f * glm::dot(oc, dir);
    float c = glm::dot(oc, oc) - radius * radius;
    return (b*b - 4.0f*a*c) >= 0.0f;
}

// ---------- Vertex format ----------
struct Vertex {
    glm::vec3 pos;
    glm::vec3 color;
};

struct Range {
    GLint  first = 0;
    GLsizei count = 0;
    bool visible = true;
};

static void seg(std::vector<Vertex>& v, glm::vec3 a, glm::vec3 b, glm::vec3 col) {
    v.push_back({a, col});
    v.push_back({b, col});
}

// ---------- Geometry builders ----------
static void build_axes(std::vector<Vertex>& v) {
    seg(v, {0,0,0}, {1.5f,0,0}, {1.0f, 0.25f, 0.25f});
    seg(v, {0,0,0}, {0,1.5f,0}, {0.25f, 1.0f, 0.25f});
    seg(v, {0,0,0}, {0,0,1.5f}, {0.25f, 0.45f, 1.0f});
}

static void build_camera_marker(std::vector<Vertex>& v) {
    // A small wireframe frustum at the origin pointing toward -z, plus a
    // little tripod showing the up vector.
    glm::vec3 col(1.0f, 0.85f, 0.2f);
    const float s = 0.08f;
    const float z = -2.0f * s;
    glm::vec3 a(-s, -s, z), b(s, -s, z), c(s, s, z), d(-s, s, z);
    glm::vec3 o(0, 0, 0);
    seg(v, o, a, col); seg(v, o, b, col); seg(v, o, c, col); seg(v, o, d, col);
    seg(v, a, b, col); seg(v, b, c, col); seg(v, c, d, col); seg(v, d, a, col);
}

static void build_viewport_rect(std::vector<Vertex>& v) {
    glm::vec3 col(0.7f, 0.8f, 1.0f);
    const float w = VIEWPORT_W * 0.5f;
    const float h = VIEWPORT_H * 0.5f;
    const float z = -FOCAL;
    glm::vec3 a(-w,-h,z), b(w,-h,z), c(w,h,z), d(-w,h,z);
    seg(v, a, b, col);
    seg(v, b, c, col);
    seg(v, c, d, col);
    seg(v, d, a, col);
}

static void build_sphere_wireframe(std::vector<Vertex>& v) {
    glm::vec3 center(SPHERE_CX, SPHERE_CY, SPHERE_CZ);
    glm::vec3 col(0.85f, 0.35f, 0.35f);
    const int slices = 48;
    const int rings  = 8;
    auto pt = [&](float phi, float theta) {
        return center + SPHERE_R * glm::vec3(
            std::sin(phi) * std::cos(theta),
            std::cos(phi),
            std::sin(phi) * std::sin(theta));
    };
    // Latitude rings
    for (int j = 1; j < rings; ++j) {
        float phi = float(M_PI) * float(j) / float(rings);
        for (int i = 0; i < slices; ++i) {
            float t1 = 2.0f*float(M_PI) * float(i)   / slices;
            float t2 = 2.0f*float(M_PI) * float(i+1) / slices;
            seg(v, pt(phi, t1), pt(phi, t2), col);
        }
    }
    // Longitude meridians
    const int meridians = 12;
    for (int m = 0; m < meridians; ++m) {
        float theta = 2.0f*float(M_PI) * float(m) / meridians;
        for (int j = 0; j < rings*2; ++j) {
            float p1 = float(M_PI) * float(j)   / float(rings*2);
            float p2 = float(M_PI) * float(j+1) / float(rings*2);
            seg(v, pt(p1, theta), pt(p2, theta), col);
        }
    }
}

static void build_tangent_cone_and_disc(std::vector<Vertex>& v) {
    // The cone tangent to the sphere from the camera origin defines exactly
    // the set of rays that satisfy `discriminant >= 0`. Its cross-section on
    // the viewport plane is the projected silhouette disc the rasterizer
    // would paint red.
    glm::vec3 center(SPHERE_CX, SPHERE_CY, SPHERE_CZ);
    float d = glm::length(center);
    float sin_th = SPHERE_R / d;
    float cos_th = std::sqrt(std::max(0.0f, 1.0f - sin_th*sin_th));

    glm::vec3 axis  = glm::normalize(center);
    glm::vec3 helper = (std::abs(axis.y) < 0.95f) ? glm::vec3(0,1,0) : glm::vec3(1,0,0);
    glm::vec3 right = glm::normalize(glm::cross(axis, helper));
    glm::vec3 up    = glm::cross(right, axis);

    const int n = 64;
    glm::vec3 cone_col(1.0f, 0.65f, 0.0f);
    glm::vec3 disc_col(1.0f, 0.15f, 0.15f);

    auto dir_at = [&](float t) {
        return axis * cos_th + (right * std::cos(t) + up * std::sin(t)) * sin_th;
    };

    // Cone surface as N rulings from the origin out past the sphere.
    for (int i = 0; i < n; ++i) {
        float t = 2.0f*float(M_PI) * float(i) / n;
        glm::vec3 dir = dir_at(t);
        seg(v, glm::vec3(0), dir * 2.5f, cone_col);
    }
    // Closed ring at the viewport plane (z = -FOCAL): the projected disc.
    for (int i = 0; i < n; ++i) {
        float t1 = 2.0f*float(M_PI) * float(i)   / n;
        float t2 = 2.0f*float(M_PI) * float(i+1) / n;
        glm::vec3 d1 = dir_at(t1);
        glm::vec3 d2 = dir_at(t2);
        glm::vec3 p1 = d1 * (-FOCAL / d1.z);
        glm::vec3 p2 = d2 * (-FOCAL / d2.z);
        seg(v, p1, p2, disc_col);
    }
}

static void build_sample_rays(std::vector<Vertex>& v) {
    const int nx = 24;
    const int ny = 14;
    const float w = VIEWPORT_W * 0.5f;
    const float h = VIEWPORT_H * 0.5f;
    const float z = -FOCAL;
    glm::vec3 origin(0,0,0);
    glm::vec3 sphere_c(SPHERE_CX, SPHERE_CY, SPHERE_CZ);

    glm::vec3 hit_col (1.00f, 0.22f, 0.22f);
    glm::vec3 miss_col(0.20f, 0.30f, 0.55f);

    for (int j = 0; j < ny; ++j) {
        for (int i = 0; i < nx; ++i) {
            float u = (i + 0.5f) / nx;
            float t = (j + 0.5f) / ny;
            glm::vec3 pixel(-w + u*VIEWPORT_W, -h + t*VIEWPORT_H, z);
            glm::vec3 dir = pixel - origin;
            bool hit = hit_sphere(sphere_c, SPHERE_R, origin, dir);
            glm::vec3 col = hit ? hit_col : miss_col;
            // Extend past the viewport so it's clear rays don't stop there.
            glm::vec3 endpoint = origin + dir * 2.2f;
            seg(v, origin, endpoint, hit ? col : col * 0.55f);
        }
    }
}

// ---------- Shader plumbing ----------
static GLuint compile(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[2048];
        glGetShaderInfoLog(s, sizeof(log), nullptr, log);
        std::fprintf(stderr, "Shader error:\n%s\n", log);
        std::exit(1);
    }
    return s;
}

static GLuint make_program() {
    const char* vs = R"(
        #version 330 core
        layout(location=0) in vec3 aPos;
        layout(location=1) in vec3 aColor;
        uniform mat4 uMVP;
        out vec3 vColor;
        void main() {
            gl_Position = uMVP * vec4(aPos, 1.0);
            vColor = aColor;
        }
    )";
    const char* fs = R"(
        #version 330 core
        in vec3 vColor;
        out vec4 FragColor;
        void main() { FragColor = vec4(vColor, 1.0); }
    )";
    GLuint v = compile(GL_VERTEX_SHADER, vs);
    GLuint f = compile(GL_FRAGMENT_SHADER, fs);
    GLuint p = glCreateProgram();
    glAttachShader(p, v);
    glAttachShader(p, f);
    glLinkProgram(p);
    GLint ok = 0;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[2048];
        glGetProgramInfoLog(p, sizeof(log), nullptr, log);
        std::fprintf(stderr, "Link error:\n%s\n", log);
        std::exit(1);
    }
    glDeleteShader(v);
    glDeleteShader(f);
    return p;
}

// ---------- Orbit camera state ----------
struct Orbit {
    float yaw    = 0.7f;
    float pitch  = 0.4f;
    float radius = 4.0f;
    glm::vec3 target = {0.0f, 0.0f, -1.0f};
    bool dragging = false;
    double last_x = 0, last_y = 0;
};
static Orbit g_orbit;

// Visibility flags for the geometry ranges (built once, toggled at runtime).
struct Visibility {
    bool axes = true, cam = true, viewport = true, sphere = true, cone = true, rays = true;
};
static Visibility g_vis;

static void cursor_cb(GLFWwindow*, double x, double y) {
    if (g_orbit.dragging) {
        float dx = float(x - g_orbit.last_x);
        float dy = float(y - g_orbit.last_y);
        g_orbit.yaw   -= dx * 0.005f;
        g_orbit.pitch += dy * 0.005f;
        if (g_orbit.pitch >  1.4f) g_orbit.pitch =  1.4f;
        if (g_orbit.pitch < -1.4f) g_orbit.pitch = -1.4f;
    }
    g_orbit.last_x = x;
    g_orbit.last_y = y;
}

static void mouse_cb(GLFWwindow*, int btn, int action, int) {
    if (btn == GLFW_MOUSE_BUTTON_LEFT) {
        g_orbit.dragging = (action == GLFW_PRESS);
    }
}

static void scroll_cb(GLFWwindow*, double, double dy) {
    g_orbit.radius *= float(std::exp(-dy * 0.1));
    if (g_orbit.radius < 0.5f)  g_orbit.radius = 0.5f;
    if (g_orbit.radius > 50.0f) g_orbit.radius = 50.0f;
}

static void key_cb(GLFWwindow* w, int key, int, int action, int) {
    if (action != GLFW_PRESS) return;
    switch (key) {
        case GLFW_KEY_ESCAPE: glfwSetWindowShouldClose(w, true); break;
        case GLFW_KEY_1: g_vis.axes     = !g_vis.axes;     break;
        case GLFW_KEY_2: g_vis.cam      = !g_vis.cam;      break;
        case GLFW_KEY_3: g_vis.viewport = !g_vis.viewport; break;
        case GLFW_KEY_4: g_vis.sphere   = !g_vis.sphere;   break;
        case GLFW_KEY_5: g_vis.cone     = !g_vis.cone;     break;
        case GLFW_KEY_6: g_vis.rays     = !g_vis.rays;     break;
        case GLFW_KEY_R: g_orbit = Orbit{}; break;
        default: break;
    }
}

int main() {
    if (!glfwInit()) {
        std::fprintf(stderr, "GLFW init failed\n");
        return 1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow* win = glfwCreateWindow(1280, 800, "Ray Tracer Visual Validation", nullptr, nullptr);
    if (!win) {
        std::fprintf(stderr, "Window creation failed\n");
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(win);
    glfwSwapInterval(1);

#if !defined(__APPLE__)
    glewExperimental = GL_TRUE;
    if (GLenum err = glewInit(); err != GLEW_OK) {
        std::fprintf(stderr, "GLEW init failed: %s\n", glewGetErrorString(err));
        glfwTerminate();
        return 1;
    }
#endif
    glfwSetCursorPosCallback(win, cursor_cb);
    glfwSetMouseButtonCallback(win, mouse_cb);
    glfwSetScrollCallback(win, scroll_cb);
    glfwSetKeyCallback(win, key_cb);

    // Build geometry, tracking ranges so we can toggle each category.
    std::vector<Vertex> verts;
    Range r_axes, r_cam, r_viewport, r_sphere, r_cone, r_rays;
    auto mark = [&](Range& r, void(*fn)(std::vector<Vertex>&)) {
        r.first = GLint(verts.size());
        fn(verts);
        r.count = GLsizei(verts.size()) - r.first;
    };
    mark(r_axes,     build_axes);
    mark(r_cam,      build_camera_marker);
    mark(r_viewport, build_viewport_rect);
    mark(r_sphere,   build_sphere_wireframe);
    mark(r_cone,     build_tangent_cone_and_disc);
    mark(r_rays,     build_sample_rays);

    GLuint vao = 0, vbo = 0;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, GLsizeiptr(verts.size() * sizeof(Vertex)),
                 verts.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void*)offsetof(Vertex, pos));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          (void*)offsetof(Vertex, color));

    GLuint prog = make_program();
    GLint  uMVP = glGetUniformLocation(prog, "uMVP");

    glEnable(GL_DEPTH_TEST);
    glLineWidth(1.5f);
    glClearColor(0.06f, 0.07f, 0.10f, 1.0f);

    while (!glfwWindowShouldClose(win)) {
        int fb_w = 0, fb_h = 0;
        glfwGetFramebufferSize(win, &fb_w, &fb_h);
        glViewport(0, 0, fb_w, fb_h);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        float cp = std::cos(g_orbit.pitch);
        glm::vec3 dir(std::sin(g_orbit.yaw) * cp,
                      std::sin(g_orbit.pitch),
                      std::cos(g_orbit.yaw) * cp);
        glm::vec3 eye  = g_orbit.target + dir * g_orbit.radius;
        glm::mat4 view = glm::lookAt(eye, g_orbit.target, glm::vec3(0, 1, 0));
        glm::mat4 proj = glm::perspective(glm::radians(50.0f),
                                          float(fb_w) / float(std::max(fb_h, 1)),
                                          0.05f, 100.0f);
        glm::mat4 mvp  = proj * view;

        glUseProgram(prog);
        glUniformMatrix4fv(uMVP, 1, GL_FALSE, glm::value_ptr(mvp));
        glBindVertexArray(vao);

        auto draw_if = [&](const Range& r, bool visible) {
            if (visible && r.count > 0) glDrawArrays(GL_LINES, r.first, r.count);
        };
        draw_if(r_axes,     g_vis.axes);
        draw_if(r_cam,      g_vis.cam);
        draw_if(r_viewport, g_vis.viewport);
        draw_if(r_sphere,   g_vis.sphere);
        draw_if(r_cone,     g_vis.cone);
        draw_if(r_rays,     g_vis.rays);

        glfwSwapBuffers(win);
        glfwPollEvents();
    }

    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glDeleteProgram(prog);
    glfwTerminate();
    return 0;
}
