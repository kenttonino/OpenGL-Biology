// Ionic bond in NaCl (Bohr-model cartoon, not to scale). OpenGL 3.3 core.
// Build: g++ -std=c++17 -Wall ionic_bond.cpp -o ionic_bond -lglfw -lGL
// Keys: SPACE = pause, R = restart
#define GL_GLEXT_PROTOTYPES          // declare modern GL functions (no GLAD needed with Mesa)
#include <GL/glcorearb.h>            // core-profile GL types, constants, functions
#define GLFW_INCLUDE_NONE            // stop GLFW from including its own GL header
#include <GLFW/glfw3.h>              // window, OpenGL context, keyboard, timer
#include <algorithm>                 // std::clamp
#include <cmath>                     // std::cos, std::sin, std::fmod
#include <cstdio>                    // std::fprintf
#include <string>                    // std::string
#include <vector>                    // std::vector
#include "../../utils_glfw/utils_glfw.hpp"
#include "./shader.hpp"
#include "./types.hpp"
#include "./add_label.hpp"

Label sodium;
Label chlorine;

constexpr float TAU = 6.2831853f;    // 2*pi, one full turn in radians
constexpr int SEG = 64;              // line segments used to approximate a circle
static GLint uOffset, uScale, uColor, uAspect;   // locations of the shader uniforms

// VBO layout: [0] center, [1..SEG+1] unit circle, then one horizontal and one vertical line.
// Draw part of that buffer at position (x, y), size s, color (r, g, b)
static void draw(GLenum mode, int first, int count, float x, float y,
                 float s, float r, float g, float b) {
    glUniform2f(uOffset, x, y);                      // set position
    glUniform2f(uScale, s, s);                       // set size, same in x and y
    glUniform3f(uColor, r, g, b);                    // set color
    glDrawArrays(mode, first, count);                // issue the draw call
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
    ring(x, y, rad);                                 // the outline
    for (int i = 0; i < n; ++i) {                    // for every electron
        float a = spin + TAU * i / n;                // its angle on the ring
        disc(x + rad * std::cos(a), y + rad * std::sin(a), 0.018f, 0.3f, 0.8f, 1.0f);  // cyan dot
    }
}

// Returns 0 before time a, 1 after time b, and a smooth ramp in between
static float ease(float a, float b, float t) {
    float u = std::clamp((t - a) / (b - a), 0.0f, 1.0f);   // linear progress, 0 to 1
    return u * u * (3.0f - 2.0f * u);                // smoothstep: soft start and stop
}

// Draw the whole picture as it looks at time t (seconds)
static void scene(float t) {
    float jump = ease(2.0f, 4.0f, t);                // electron transfer, t = 2 to 4 s
    float pull = ease(5.0f, 7.5f, t);                // ions attract, t = 5 to 7.5 s
    float naX = -0.8f + 0.29f * pull;                // Na moves right
    float clX =  0.8f - 0.29f * pull;                // Cl moves left
    float spin = 0.6f * t;                           // shell rotation angle

    // Names under each atom (white); they move with the atoms
    draw(GL_LINES, sodium.first, sodium.count, naX, -0.68f, 0.022f, 1.0f, 1.0f, 1.0f);
    draw(GL_LINES, chlorine.first, chlorine.count, clX, -0.68f, 0.022f, 1.0f, 1.0f, 1.0f);

    // Na: 2,8,1
    disc(naX, 0, 0.07f, 0.6f, 0.4f, 0.9f);           // purple nucleus
    shell(naX, 0, 0.14f, 2, spin);                   // shell 1: 2 electrons
    shell(naX, 0, 0.26f, 8, -spin);                  // shell 2: 8 electrons, opposite spin
    if (jump < 1.0f) ring(naX, 0, 0.40f);            // shell 3 disappears once emptied

    // Cl: 2,8,7 (+1 gap at angle pi, facing Na)
    disc(clX, 0, 0.09f, 0.3f, 0.8f, 0.35f);          // green nucleus
    shell(clX, 0, 0.16f, 2, spin);                   // shell 1: 2 electrons
    shell(clX, 0, 0.30f, 8, -spin);                  // shell 2: 8 electrons
    ring(clX, 0, 0.46f);                             // shell 3 outline
    for (int i = 1; i < 8; ++i) {                    // 7 of 8 slots; slot 0 stays empty
        float a = TAU / 2 + TAU * i / 8;             // slot angle, counted from the gap
        disc(clX + 0.46f * std::cos(a), 0.46f * std::sin(a), 0.018f, 0.3f, 0.8f, 1.0f);
    }

    // The transferred electron
    float sx = naX + 0.40f, ex = clX - 0.46f;        // start x (on Na), end x (the Cl gap)
    disc(sx + (ex - sx) * jump,                      // x: interpolate from start to end
         0.25f * std::sin(jump * TAU / 2),           // y: arc up and back down
         0.025f, 1.0f, 0.85f, 0.2f);                 // radius, yellow

    // Charges: Na+ and Cl-
    if (jump >= 1.0f) {                              // only after the transfer
        const int H = SEG + 2, V = SEG + 4;          // start of horizontal and vertical lines
        draw(GL_LINES, H, 2, naX, 0.6f, 0.05f, 1.0f, 0.4f, 0.4f);   // red "+", horizontal
        draw(GL_LINES, V, 2, naX, 0.6f, 0.05f, 1.0f, 0.4f, 0.4f);   // red "+", vertical
        draw(GL_LINES, H, 2, clX, 0.6f, 0.05f, 0.4f, 0.6f, 1.0f);   // blue "-"
    }
}

void ionic(void) {
    glfw_setup();
    GLFWwindow* window = glfw_create_window("NaCl Ionic Bonding");
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    std::vector<float> v = {0, 0};                   // vertex 0: circle center
    for (int i = 0; i <= SEG; ++i) {                 // points around the unit circle
        v.push_back(std::cos(TAU * i / SEG));        // x
        v.push_back(std::sin(TAU * i / SEG));        // y
    }
    v.insert(v.end(), {-1, 0, 1, 0, 0, -1, 0, 1});   // horizontal line, then vertical line

    sodium = add_label(v, "SODIUM");
    chlorine = add_label(v, "CHLORINE");

    GLuint vao, vbo;                                 // vertex array and vertex buffer handles
    glGenVertexArrays(1, &vao);                      // create the VAO (stores vertex layout)
    glBindVertexArray(vao);                          // make it active
    glGenBuffers(1, &vbo);                           // create the VBO (GPU memory)
    glBindBuffer(GL_ARRAY_BUFFER, vbo);              // make it active
    glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(float), v.data(), GL_STATIC_DRAW);  // upload
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);   // attribute 0 = 2 floats
    glEnableVertexAttribArray(0);                    // turn attribute 0 on

    GLuint prog = glCreateProgram();                 // program = vertex + fragment shader
    GLuint vertex_shader = compile_shader(GL_VERTEX_SHADER, VERTEX_SHADER);
    GLuint fragment_shader = compile_shader(GL_FRAGMENT_SHADER, FRAGMENT_SHADER);
    glAttachShader(prog, vertex_shader);                        // add vertex shader
    glAttachShader(prog, fragment_shader);                        // add fragment shader
    glLinkProgram(prog);                             // link them together
    glDeleteShader(vertex_shader);                              // shader objects no longer needed
    glDeleteShader(fragment_shader);
    glUseProgram(prog);                              // use this program for all drawing
    uOffset = glGetUniformLocation(prog, "offset");  // look up each uniform by name
    uScale  = glGetUniformLocation(prog, "scale");
    uColor  = glGetUniformLocation(prog, "color");
    uAspect = glGetUniformLocation(prog, "aspect");

    double last = glfwGetTime(), t = 0;              // previous frame time, animation time
    bool paused = false, spaceWas = false;           // pause state, previous Space state
    while (!glfwWindowShouldClose(window)) {            // main loop, one pass per frame
        double now = glfwGetTime();                  // seconds since GLFW started
        if (!paused) t += now - last;                // advance animation unless paused
        last = now;                                  // remember for the next frame

        bool space = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;   // is Space down?
        if (space && !spaceWas) paused = !paused;    // toggle once per press
        spaceWas = space;                            // remember for the next frame
        if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS) t = 0;         // restart

        int w, h;                                    // window size in pixels
        glfwGetFramebufferSize(window, &w, &h);
        if (w > 0 && h > 0) {                        // skip when minimized
            glViewport(0, 0, w, h);                  // draw over the whole window
            glUniform1f(uAspect, static_cast<float>(w) / h);   // send aspect ratio
            glClearColor(0.0f, 0.0f, 0.0f, 1.0f);    // background: pure black
            glClear(GL_COLOR_BUFFER_BIT);            // erase the previous frame
            scene(static_cast<float>(std::fmod(t, 10.0)));     // draw; loops every 10 s
        }
        glfwSwapBuffers(window);                        // show the finished frame
        glfwPollEvents();                            // process keyboard and window events
    }
    glDeleteProgram(prog);                           // free GPU resources
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glfwTerminate();                                 // close window, shut down GLFW
}
