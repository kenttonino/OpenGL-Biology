#include <GLFW/glfw3.h>
#include <cstdio>
#include <cstdlib>
#include <string>

GLFWwindow* glfw_create_window(std::string window_title) {
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_SAMPLES, 4);
  glfwWindowHint(GLFW_MAXIMIZED, GLFW_TRUE);
  GLFWwindow* window = glfwCreateWindow(1280, 720, window_title.data(), nullptr, nullptr);
  if (!window) {
    glfwTerminate();
    perror("Failed to create window.");
    exit(1);
  }

  return window;
}
