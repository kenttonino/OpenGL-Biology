#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
#include "../../utils_glfw/utils_glfw.hpp"
#include "./shader.hpp"
#include "./types.hpp"
#include "./add_label.hpp"

Label sodium;
Label chlorine;

constexpr float TAU = 6.2831853f;
constexpr int SEG = 64;
static GLint uOffset, uScale, uColor, uAspect;

// VBO layout: [0] center, [1..SEG+1] unit circle, then one horizontal and one vertical line.
// Draw part of that buffer at position (x, y), size s, color (r, g, b)
static void draw(GLenum mode, int first, int count, float x, float y,
                 float s, float r, float g, float b) {
    glUniform2f(uOffset, x, y);
    glUniform2f(uScale, s, s);
    glUniform3f(uColor, r, g, b);
    glDrawArrays(mode, first, count);
}
// Filled circle: a triangle fan around the center vertex
static void disc(float x, float y, float rad, float r, float g, float b) {
    draw(GL_TRIANGLE_FAN, 0, SEG + 2, x, y, rad, r, g, b);
}
// Gray circle outline, used for an electron shell
static void ring(float x, float y, float rad) {
    draw(GL_LINE_LOOP, 1, SEG, x, y, rad, 0.35f, 0.35f, 0.4f);
}

// One electron shell: a ring plus n evenly spaced electrons, rotated by spin
static void shell(float x, float y, float rad, int n, float spin) {
    ring(x, y, rad);
    for (int i = 0; i < n; ++i) {
        float a = spin + TAU * i / n;
        disc(x + rad * std::cos(a), y + rad * std::sin(a), 0.018f, 0.3f, 0.8f, 1.0f);
    }
}

// Returns 0 before time a, 1 after time b, and a smooth ramp in between
static float ease(float a, float b, float t) {
    float u = std::clamp((t - a) / (b - a), 0.0f, 1.0f);
    return u * u * (3.0f - 2.0f * u);
}

// Draw the whole picture as it looks at time t (seconds)
static void scene(float t) {
    float jump = ease(2.0f, 4.0f, t);
    float pull = ease(5.0f, 7.5f, t);
    float naX = -0.8f + 0.29f * pull;
    float clX =  0.8f - 0.29f * pull;
    float spin = 0.6f * t;

    // Names under each atom (white); they move with the atoms
    draw(GL_LINES, sodium.first, sodium.count, naX, -0.68f, 0.022f, 1.0f, 1.0f, 1.0f);
    draw(GL_LINES, chlorine.first, chlorine.count, clX, -0.68f, 0.022f, 1.0f, 1.0f, 1.0f);

    // Na: 2,8,1
    disc(naX, 0, 0.07f, 0.6f, 0.4f, 0.9f);
    shell(naX, 0, 0.14f, 2, spin);
    shell(naX, 0, 0.26f, 8, -spin);
    if (jump < 1.0f) ring(naX, 0, 0.40f);

    // Cl: 2,8,7 (+1 gap at angle pi, facing Na)
    disc(clX, 0, 0.09f, 0.3f, 0.8f, 0.35f);
    shell(clX, 0, 0.16f, 2, spin);
    shell(clX, 0, 0.30f, 8, -spin);
    ring(clX, 0, 0.46f);
    for (int i = 1; i < 8; ++i) {
        float a = TAU / 2 + TAU * i / 8;
        disc(clX + 0.46f * std::cos(a), 0.46f * std::sin(a), 0.018f, 0.3f, 0.8f, 1.0f);
    }

    // The transferred electron
    float sx = naX + 0.40f, ex = clX - 0.46f;
    disc(sx + (ex - sx) * jump,
         0.25f * std::sin(jump * TAU / 2),
         0.025f, 1.0f, 0.85f, 0.2f);

    // Charges: Na+ and Cl-
    if (jump >= 1.0f) {
        const int H = SEG + 2, V = SEG + 4;
        draw(GL_LINES, H, 2, naX, 0.6f, 0.05f, 1.0f, 0.4f, 0.4f);
        draw(GL_LINES, V, 2, naX, 0.6f, 0.05f, 1.0f, 0.4f, 0.4f);
        draw(GL_LINES, H, 2, clX, 0.6f, 0.05f, 0.4f, 0.6f, 1.0f);
    }
}

void ionic(void) {
    glfw_setup();
    GLFWwindow* window = glfw_create_window("NaCl Ionic Bonding");
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    std::vector<float> v = {0, 0};
    for (int i = 0; i <= SEG; ++i) {
        v.push_back(std::cos(TAU * i / SEG));
        v.push_back(std::sin(TAU * i / SEG));
    }
    v.insert(v.end(), {-1, 0, 1, 0, 0, -1, 0, 1});

    sodium = add_label(v, "SODIUM");
    chlorine = add_label(v, "CHLORINE");

    GLuint vao, vbo;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(float), v.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);
    glEnableVertexAttribArray(0);

    GLuint prog = glCreateProgram();
    GLuint vertex_shader = compile_shader(GL_VERTEX_SHADER, VERTEX_SHADER);
    GLuint fragment_shader = compile_shader(GL_FRAGMENT_SHADER, FRAGMENT_SHADER);
    glAttachShader(prog, vertex_shader);
    glAttachShader(prog, fragment_shader);
    glLinkProgram(prog);
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);
    glUseProgram(prog);
    uOffset = glGetUniformLocation(prog, "offset");
    uScale  = glGetUniformLocation(prog, "scale");
    uColor  = glGetUniformLocation(prog, "color");
    uAspect = glGetUniformLocation(prog, "aspect");

    double last = glfwGetTime(), t = 0;
    bool paused = false, spaceWas = false;
    while (!glfwWindowShouldClose(window)) {
        double now = glfwGetTime();
        if (!paused) t += now - last;
        last = now;

        bool space = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;
        if (space && !spaceWas) paused = !paused;
        spaceWas = space;
        if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) t = 0;

        int w, h;
        glfwGetFramebufferSize(window, &w, &h);
        if (w > 0 && h > 0) {
            glViewport(0, 0, w, h);
            glUniform1f(uAspect, static_cast<float>(w) / h);
            glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            scene(static_cast<float>(std::fmod(t, 10.0)));
        }
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glDeleteProgram(prog);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glfwTerminate();
}
