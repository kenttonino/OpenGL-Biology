#define GL_GLEXT_PROTOYPES
#include <GL/glcorearb.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <stdbool.h>
#include <stdlib.h>
#include "./types.h"

// 2*pie, one full turn in radians.
#define TAU 6.2831853f
// Used to approximate the circle.
#define LINE_SEGMENT 64
// Room for all vertex data (x, y pairs).
#define MAX_FLOATS 1024

// Locations of the shader uniforms.
GLint uOffset;
GLint uScale;
GLint uColor;
GLint uAspect;

// Runs once per vertex and decides where it lands on screen.
char* VERTEX_SHADER =
  "#version 330 core\n"
  "layout(location = 0) in vec2 p;\n"
  "uniform vec2 offset, scale;\n"
  "uniform float aspect;\n"
  "void main() {\n"
  "    vec2 w = p * scale + offset;\n"
  "    gl_Position = vec4(w.x / aspect, w.y, 0.0, 1.0);\n"
  "}\n";

// Runs once per covered pixel and decides its color.
char* FRAGMENT_SHADER =
  "#version 330 core\n"
  "uniform vec3 color;\n"
  "out vec4 frag;\n"
  "void main() { frag = vec4(color, 1.0); }\n";

// Where each name sits inside the vertex buffer.
Label sodium;
Label chlorine;

// Vertex buffer on the CPU side.
float vertex_buffer[MAX_FLOATS];
// Number of floats used so far, wwhich is also the index of the next free slot.
int number_of_floats = 0;

// Never write past the array.
void append_vertex(float x, float y) {
  if (number_of_floats + 2 > MAX_FLOATS) {
    abort();
  }

  vertex_buffer[number_of_floats++] = x;
  vertex_buffer[number_of_floats++] = y;
}

void ionic(void) {

}
