#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <glad/gl.h>
#include <iostream>

int main() {
  // init GLFW
  if (!glfwInit()) {
    std::cerr << "glfwInit failed\n";
    return 1;
  }

  // opengl 3.3 core context prompt
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  // create window
  GLFWwindow *window =
      glfwCreateWindow(800, 600, "Rectangle", nullptr, nullptr);
  if (!window) {
    std::cerr << "glfwCreateWindow failed\n";
    glfwTerminate();
    return 1;
  }

  // make context current on this thread
  glfwMakeContextCurrent(window);
}
