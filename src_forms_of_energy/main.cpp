#include <cstdio>
#include <cstring>
#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

int main(int argc, char** argv) {
  if (argc == 1) {
    std::cout << "Pass the --example flag, its required." << std::endl;
    return 1;
  }

  if (strcmp(argv[1], "--example=") == 0) {
    std::cout << "Pass the --example value." << std::endl;
    return 1;
  }

  std::cout << argv[1] << std::endl;

  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  return 0;
}
