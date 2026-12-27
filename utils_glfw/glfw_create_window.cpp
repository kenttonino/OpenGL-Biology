#include <GLFW/glfw3.h>
#include <cstdio>
#include <cstdlib>
#include <string>

void glfw_create_window(std::string window_title) {
  if (!glfwInit()) {
    perror("Failed to initialize GLFW.");
    exit(1);
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_SAMPLES, 4);
  glfwWindowHint(GLFW_MAXIMIZED, GLFW_TRUE);
  GLFWwindow* win = glfwCreateWindow(1000, 1000, window_title.data(), nullptr, nullptr);
  if (!win) {
    glfwTerminate();
    perror("Failed to create GLFW Window.");
    exit(1);
  }
  glfwMakeContextCurrent(win);

  while (!glfwWindowShouldClose(win)) {
    if (glfwGetKey(win, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
      break;
    }

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glfwSwapBuffers(win);
    glfwPollEvents();
  }

  glfwTerminate();
}
