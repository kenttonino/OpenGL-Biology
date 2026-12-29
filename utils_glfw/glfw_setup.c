#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>

void glfw_setup(void) {
  if (!glfwInit()) {
    perror("Failed to initialize GLFW.");
    exit(1);
  }
}
