#include <GLFW/glfw3.h>
#include <iostream>

int main(void) {
  if (!glfwInit()) {
    std::cout << "Failed to initialize GLFW." << std::endl;
    return 1;
  }

  GLFWwindow* win = glfwCreateWindow(1000, 1000, "Hello OpenGL!", nullptr, nullptr);
  if (!win) {
    glfwTerminate();
    std::cout << "Failed to create GLFW Window." << std::endl;
    return 1;
  }
  glfwMakeContextCurrent(win);

  while (!glfwWindowShouldClose(win)) {
    if (glfwGetKey(win, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
      break;
    }

    glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glfwSwapBuffers(win);
    glfwPollEvents();
  }

  glfwTerminate();
  return 0;
}
