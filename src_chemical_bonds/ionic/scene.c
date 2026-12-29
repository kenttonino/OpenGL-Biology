#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#define GLFW_INCLUDE_NONE
#include "./types.h"

void draw(
  GLenum mode,
  int first,
  int count,
  float x,
  float y,
  float s,
  float red,
  float green,
  float blue,
  GLint u_offset,
  GLint u_scale,
  GLint u_color
) {
 glUniform2f(u_offset, x, y);
 glUniform2f(u_scale, s, s);
 glUniform3f(u_color, red, green, blue);
 glDrawArrays(mode, first, count);
}

void disc(
  float x,
  float y,
  float radian,
  float red,
  float green,
  float blue,
  GLint u_offset,
  GLint u_scale,
  GLint u_color
) {
  draw(GL_TRIANGLE_FAN, 0, SEG + 2, x, y, radian, red, green, blue, u_offset, u_scale, u_color);
}
