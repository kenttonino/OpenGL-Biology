#include <GLFW/glfw3.h>
#include <stdio.h>

int main(void) {
  if (!glfwInit()) {
    printf("Failed to initialize GLFW. \n");
    return 1;
  }

  GLFWwindow* win = glfwCreateWindow(1000, 1000, "Hello OpenGL!", NULL, NULL);
  if (!win) {
    glfwTerminate();
    printf("Failed to create GLFW Window. \n");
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
