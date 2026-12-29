#ifndef SRC_CHEMICAL_BONDS_IONIC_SCENE_H
#define SRC_CHEMICAL_BONDS_IONIC_SCENE_H
#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#define GLFW_INCLUDE_NONE

extern void draw(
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
);

extern void disc(
  float x,
  float y,
  float radian,
  float red,
  float green,
  float blue,
  GLint u_offset,
  GLint u_scale,
  GLint u_color
);

extern void ring(
  float x,
  float y,
  float radian,
  GLint u_offset,
  GLint u_scale,
  GLint u_color
);

extern void shell(
  float x,
  float y,
  float radian,
  int n,
  float spin,
  GLint u_offset,
  GLint u_scale,
  GLint u_color
);

extern float clampf(float x, float lo, float hi);

extern float ease(float a, float b, float t);

#endif
