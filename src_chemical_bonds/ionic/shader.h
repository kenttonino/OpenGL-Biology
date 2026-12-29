#ifndef SRC_CHEMICAL_BONDS_IONIC_SHADER_H
#define SRC_CHEMICAL_BONDS_IONIC_SHADER_H
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

static const char* VERTEX_SHADER =
    "#version 330 core\n"
    "layout(location = 0) in vec2 p;\n"
    "uniform vec2 offset, scale;\n"
    "uniform float aspect;\n"
    "void main() {\n"
    "    vec2 w = p * scale + offset;\n"
    "    gl_Position = vec4(w.x / aspect, w.y, 0.0, 1.0);\n"
    "}\n";

static const char* FRAGMENT_SHADER =
    "#version 330 core\n"
    "uniform vec3 color;\n"
    "out vec4 frag;\n"
    "void main() { frag = vec4(color, 1.0); }\n";

GLuint compile_shader(GLenum type, const char* source);

#endif
