#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAU 6.2831853f
#define SEG 64
#define MAX_FLOATS 1024
static GLint uOffset, uScale, uColor, uAspect;

static const char* VS =
    "#version 330 core\n"
    "layout(location = 0) in vec2 p;\n"
    "uniform vec2 offset, scale;\n"
    "uniform float aspect;\n"
    "void main() {\n"
    "    vec2 w = p * scale + offset;\n"
    "    gl_Position = vec4(w.x / aspect, w.y, 0.0, 1.0);\n"
    "}\n";

static const char* FS =
    "#version 330 core\n"
    "uniform vec3 color;\n"
    "out vec4 frag;\n"
    "void main() { frag = vec4(color, 1.0); }\n";

typedef struct { int first, count; float width; } Label;
static Label sodium, chlorine;

static float v[MAX_FLOATS];
static int n = 0;

static void push(float x, float y) {
    if (n + 2 > MAX_FLOATS) abort();
    v[n++] = x;
    v[n++] = y;
}

static const char* glyph(char c) {
    switch (c) {
    case 'C': return "240404000020";
    case 'D': return "000404141423232121101000";
    case 'E': return "0004042402120020";
    case 'H': return "000420240222";
    case 'I': return "042414100020";
    case 'L': return "04000020";
    case 'M': return "0004041212242420";
    case 'N': return "000404202024";
    case 'O': return "0004042424202000";
    case 'R': return "00040424242222021220";
    case 'S': return "24040402022222202000";
    case 'U': return "040000202024";
    default:  return "";
    }
}

static Label addText(const char* word) {
    float width = strlen(word) * 3.0f - 1.0f;
    int first = n / 2;
    float left = -width / 2;
    for (const char* c = word; *c; ++c) {
        const char* g = glyph(*c);
        for (int i = 0; g[i]; i += 2)
            push(left + (g[i] - '0'), (float)(g[i + 1] - '0'));
        left += 3.0f;
    }
    return (Label){first, n / 2 - first, width};
}

static GLuint compile(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, NULL);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char msg[512];
        glGetShaderInfoLog(s, sizeof msg, NULL, msg);
        fprintf(stderr, "shader: %s\n", msg);
    }
    return s;
}

static void draw(GLenum mode, int first, int count, float x, float y,
                 float s, float r, float g, float b) {
    glUniform2f(uOffset, x, y);
    glUniform2f(uScale, s, s);
    glUniform3f(uColor, r, g, b);
    glDrawArrays(mode, first, count);
}

static void disc(float x, float y, float rad, float r, float g, float b) {
    draw(GL_TRIANGLE_FAN, 0, SEG + 2, x, y, rad, r, g, b);
}

static void ring(float x, float y, float rad) {
    draw(GL_LINE_LOOP, 1, SEG, x, y, rad, 0.35f, 0.35f, 0.4f);
}

static void shell(float x, float y, float rad, int n, float spin) {
    ring(x, y, rad);
    for (int i = 0; i < n; ++i) {
        float a = spin + TAU * i / n;
        disc(x + rad * cosf(a), y + rad * sinf(a), 0.018f, 0.3f, 0.8f, 1.0f);
    }
}

static float clampf(float x, float lo, float hi) {
    return x < lo ? lo : (x > hi ? hi : x);
}

static float ease(float a, float b, float t) {
    float u = clampf((t - a) / (b - a), 0.0f, 1.0f);
    return u * u * (3.0f - 2.0f * u);
}

static void scene(float t) {
    float jump = ease(2.0f, 4.0f, t);
    float pull = ease(5.0f, 7.5f, t);
    float naX = -0.8f + 0.29f * pull;
    float clX =  0.8f - 0.29f * pull;
    float spin = 0.6f * t;

    draw(GL_LINES, sodium.first, sodium.count, naX, -0.68f, 0.022f, 1.0f, 1.0f, 1.0f);
    draw(GL_LINES, chlorine.first, chlorine.count, clX, -0.68f, 0.022f, 1.0f, 1.0f, 1.0f);

    disc(naX, 0, 0.07f, 0.6f, 0.4f, 0.9f);
    shell(naX, 0, 0.14f, 2, spin);
    shell(naX, 0, 0.26f, 8, -spin);
    if (jump < 1.0f) ring(naX, 0, 0.40f);

    disc(clX, 0, 0.09f, 0.3f, 0.8f, 0.35f);
    shell(clX, 0, 0.16f, 2, spin);
    shell(clX, 0, 0.30f, 8, -spin);
    ring(clX, 0, 0.46f);
    for (int i = 1; i < 8; ++i) {
        float a = TAU / 2 + TAU * i / 8;
        disc(clX + 0.46f * cosf(a), 0.46f * sinf(a), 0.018f, 0.3f, 0.8f, 1.0f);
    }

    float sx = naX + 0.40f, ex = clX - 0.46f;
    disc(sx + (ex - sx) * jump,
         0.25f * sinf(jump * TAU / 2),
         0.025f, 1.0f, 0.85f, 0.2f);

    if (jump >= 1.0f) {
        const int H = SEG + 2, V = SEG + 4;
        draw(GL_LINES, H, 2, naX, 0.6f, 0.05f, 1.0f, 0.4f, 0.4f);
        draw(GL_LINES, V, 2, naX, 0.6f, 0.05f, 1.0f, 0.4f, 0.4f);
        draw(GL_LINES, H, 2, clX, 0.6f, 0.05f, 0.4f, 0.6f, 1.0f);
    }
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
    glBufferData(GL_ARRAY_BUFFER, n * sizeof(float), v, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(0);

    GLuint prog = glCreateProgram();
    GLuint vs = compile(GL_VERTEX_SHADER, VS), fs = compile(GL_FRAGMENT_SHADER, FS);
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glLinkProgram(prog);
    glDeleteShader(vs);
    glDeleteShader(fs);
    glUseProgram(prog);
    uOffset = glGetUniformLocation(prog, "offset");
    uScale  = glGetUniformLocation(prog, "scale");
    uColor  = glGetUniformLocation(prog, "color");
    uAspect = glGetUniformLocation(prog, "aspect");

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
            glUniform1f(uAspect, (float)w / h);
            glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            scene((float)fmod(t, 10.0));
        }
        glfwSwapBuffers(win);
        glfwPollEvents();
    }
    glDeleteProgram(prog);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glfwTerminate();
}
