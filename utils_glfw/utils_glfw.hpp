#ifndef UTILS_GLFW_HPP
#define UTILS_GLFW_HPP
#include <GLFW/glfw3.h>
#include <string>

extern void glfw_setup(void);
extern GLFWwindow* glfw_create_window(std::string window_title);

#endif
