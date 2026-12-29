#define GL_GLEXT_PROTOTYPES
#include <GL/glcorearb.h>
#define GLFW_INCLUDE_NONE
#include <math.h>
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

void ring(
  float x,
  float y,
  float radian,
  GLint u_offset,
  GLint u_scale,
  GLint u_color
) {
  draw(GL_LINE_LOOP, 1, SEG, x, y, radian, 0.35f, 0.35f, 0.4f, u_offset, u_scale, u_color);
}

void shell(
  float x,
  float y,
  float radian,
  int n,
  float spin,
  GLint u_offset,
  GLint u_scale,
  GLint u_color
) {
  ring(x, y, radian, u_offset, u_scale, u_color);

  for (int i = 0; i < n; ++i) {
    float a = spin + TAU * i / n;
    disc(x + radian * cosf(a), y + radian * sinf(a), 0.018f, 0.3f, 0.8f, 1.0f, u_offset, u_scale, u_color);
  }
}

float clampf(float x, float lo, float hi) {
  return x < lo ? lo : (x > hi ? hi : x);
}

float ease(float a, float b, float t) {
  float u = clampf((t - a) / (b - a), 0.0f, 1.0f);
  return u * u * (3.0f - 2.0f * u);
}

void scene(
  float t,
  GLint u_offset,
  GLint u_scale,
  GLint u_color,
  Label sodium,
  Label chlorine
) {
    float jump = ease(2.0f, 4.0f, t);
    float pull = ease(5.0f, 7.5f, t);
    float naX = -0.8f + 0.29f * pull;
    float clX =  0.8f - 0.29f * pull;
    float spin = 0.6f * t;

    draw(GL_LINES, sodium.first, sodium.count, naX, -0.68f, 0.022f, 1.0f, 1.0f, 1.0f, u_offset, u_scale, u_color);
    draw(GL_LINES, chlorine.first, chlorine.count, clX, -0.68f, 0.022f, 1.0f, 1.0f, 1.0f, u_offset, u_scale, u_color);

    disc(naX, 0, 0.07f, 0.6f, 0.4f, 0.9f, u_offset, u_scale, u_color);
    shell(naX, 0, 0.14f, 2, spin, u_offset, u_scale, u_color);
    shell(naX, 0, 0.26f, 8, -spin, u_offset, u_scale, u_color);
    if (jump < 1.0f) ring(naX, 0, 0.40f, u_offset, u_scale, u_color);

    disc(clX, 0, 0.09f, 0.3f, 0.8f, 0.35f, u_offset, u_scale, u_color);
    shell(clX, 0, 0.16f, 2, spin, u_offset, u_scale, u_color);
    shell(clX, 0, 0.30f, 8, -spin, u_offset, u_scale, u_color);
    ring(clX, 0, 0.46f, u_offset, u_scale, u_color);
    for (int i = 1; i < 8; ++i) {
        float a = TAU / 2 + TAU * i / 8;
        disc(clX + 0.46f * cosf(a), 0.46f * sinf(a), 0.018f, 0.3f, 0.8f, 1.0f, u_offset, u_scale, u_color);
    }

    float sx = naX + 0.40f, ex = clX - 0.46f;
    disc(sx + (ex - sx) * jump,
         0.25f * sinf(jump * TAU / 2),
         0.025f, 1.0f, 0.85f, 0.2f, u_offset, u_scale, u_color);

    if (jump >= 1.0f) {
        const int H = SEG + 2, V = SEG + 4;
        draw(GL_LINES, H, 2, naX, 0.6f, 0.05f, 1.0f, 0.4f, 0.4f, u_offset, u_scale, u_color);
        draw(GL_LINES, V, 2, naX, 0.6f, 0.05f, 1.0f, 0.4f, 0.4f, u_offset, u_scale, u_color);
        draw(GL_LINES, H, 2, clX, 0.6f, 0.05f, 0.4f, 0.6f, 1.0f, u_offset, u_scale, u_color);
    }
}
