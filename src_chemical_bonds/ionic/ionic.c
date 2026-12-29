#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "./shader.h"
#include "./types.h"
#include "./vertex.h"
#include "./scene.h"

static GLint u_offset;
static GLint u_scale;
static GLint u_color;
static GLint u_aspect;
static Label sodium;
static Label chlorine;

static float vertex_buffer[MAX_FLOATS];
static int floats_count = 0;

static void push(float x, float y) {
    if (floats_count + 2 > MAX_FLOATS) abort();
    vertex_buffer[floats_count++] = x;
    vertex_buffer[floats_count++] = y;
}

static Label addText(const char* word) {
    float width = strlen(word) * 3.0f - 1.0f;
    int first = floats_count / 2;
    float left = -width / 2;
    for (const char* c = word; *c; ++c) {
        const char* g = vertex_glyph(*c);
        for (int i = 0; g[i]; i += 2)
            push(left + (g[i] - '0'), (float)(g[i + 1] - '0'));
        left += 3.0f;
    }
    return (Label){first, floats_count / 2 - first, width};
}

void ionic(void) {
    if (!glfwInit()) return;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_MAXIMIZED, GLFW_TRUE);
    GLFWwindow* win = glfwCreateWindow(1280, 720, "NaCl ionic bond", NULL, NULL);
    if (!win) { glfwTerminate(); return; }
    glfwMakeContextCurrent(win);
    glfwSwapInterval(1);

    push(0, 0);
    for (int i = 0; i <= SEG; ++i)
        push(cosf(TAU * i / SEG), sinf(TAU * i / SEG));
    push(-1, 0); push(1, 0);
    push(0, -1); push(0, 1);
    sodium = addText("SODIUM");
    chlorine = addText("CHLORINE");

    GLuint vao, vbo;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, floats_count * sizeof(float), vertex_buffer, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, NULL);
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
    u_offset = glGetUniformLocation(prog, "offset");
    u_scale  = glGetUniformLocation(prog, "scale");
    u_color  = glGetUniformLocation(prog, "color");
    u_aspect = glGetUniformLocation(prog, "aspect");

    double last = glfwGetTime(), t = 0;
    bool paused = false, spaceWas = false;
    while (!glfwWindowShouldClose(win)) {
        double now = glfwGetTime();
        if (!paused) t += now - last;
        last = now;

        bool space = glfwGetKey(win, GLFW_KEY_SPACE) == GLFW_PRESS;
        if (space && !spaceWas) paused = !paused;
        spaceWas = space;
        if (glfwGetKey(win, GLFW_KEY_R) == GLFW_PRESS) t = 0;

        int w, h;
        glfwGetFramebufferSize(win, &w, &h);
        if (w > 0 && h > 0) {
            glViewport(0, 0, w, h);
            glUniform1f(u_aspect, (float)w / h);
            glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            scene((float)fmod(t, 10.0), u_offset, u_scale, u_color, sodium, chlorine);
        }
        glfwSwapBuffers(win);
        glfwPollEvents();
    }
    glDeleteProgram(prog);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glfwTerminate();
}
