#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#define GLFW_INCLUDE_NONE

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
