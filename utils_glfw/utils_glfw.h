#ifndef UTILS_GLFW_H
#define UTILS_GLFW_H
#include <GLFW/glfw3.h>
#include <string>

extern void glfw_setup(void);
extern GLFWwindow* glfw_create_window(char* window_title);

#endif
