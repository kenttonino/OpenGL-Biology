#ifndef SRC_CHEMICAL_BONDS_SHADER_HPP
#define SRC_CHEMICAL_BONDS_SHADER_HPP
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <cmath>
#include <cstdio>

// Runs once per vertex and decides where it lands on screen.
static const char* VERTEX_SHADER = R"(#version 330 core
layout(location = 0) in vec2 p;      // input vertex position (attribute 0)
uniform vec2 offset, scale;          // where to put the shape and how big
uniform float aspect;                // window width / height
void main() {
    vec2 w = p * scale + offset;     // resize the unit shape, then move it
    gl_Position = vec4(w.x / aspect, w.y, 0.0, 1.0);   // divide x so circles stay round
})";

// Runs once per covered pixel and decides its color.
static const char* FRAGMENT_SHADER = R"(#version 330 core
uniform vec3 color;                  // RGB color of the current shape
out vec4 frag;                       // output pixel color
void main() { frag = vec4(color, 1.0); })";

extern GLuint compile_shader(GLenum type, const char* source);

#endif
