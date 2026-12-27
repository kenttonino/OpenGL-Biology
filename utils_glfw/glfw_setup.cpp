#include <GLFW/glfw3.h>
#include <cstdio>
#include <cstdlib>

void glfw_setup(void) {
  if (!glfwInit()) {
    perror("Failed to initialize GLFW.");
    exit(1);
  }
}
