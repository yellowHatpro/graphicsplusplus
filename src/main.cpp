#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <fstream>
#include <glad/gl.h>
#include <iostream>
#include <sstream>
#include <string>

static unsigned int compileShader(unsigned int type, const char *src) {
  unsigned int shader = glCreateShader(type);
  glShaderSource(shader, 1, &src, nullptr);
  glCompileShader(shader);

  int ok = 0;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
  if (!ok) {
    char log[1024];
    glGetShaderInfoLog(shader, 1024, nullptr, log);
    std::cerr << "Shader compile error\n" << log << "\n";
  }
  return shader;
}

static std::string readFile(const char *path) {
  std::ifstream file(path, std::ios::in);
  if (!file) {
    throw std::runtime_error(std::string("Failed to open ") + path);
  }
  std::ostringstream contents;
  contents << file.rdbuf();
  return contents.str();
}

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

  // this is why need GLAD (a loader)
  // OpenGL functions are not normal linked functions.
  // OpenGL functions are dynamically provided by the driver, and GLAD is what
  // connects your program to those functions at runtime.
  if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
    std::cerr << "gladLoadGL failed\n";
    glfwDestroyWindow(window);
    glfwTerminate();
    return 1;
  } // now we can safely call openGL functions, like glCreateShader etc after
    // this loading process

  std::string vsSrc = readFile("shaders/basic.vert");
  std::string fsSrc = readFile("shaders/basic.frag");

  unsigned int vs = compileShader(GL_VERTEX_SHADER, vsSrc.c_str());
  unsigned int fs = compileShader(GL_FRAGMENT_SHADER, fsSrc.c_str());

  unsigned int program = glCreateProgram();
  glAttachShader(program, vs);
  glAttachShader(program, fs);
  glLinkProgram(program);

  int linked = 0;
  glGetProgramiv(program, GL_LINK_STATUS, &linked);
  if (!linked) {
    char log[1024];
    glGetProgramInfoLog(program, 1024, nullptr, log);
    std::cerr << "Program link error:\n" << log << "\n";
  }

  glDeleteShader(vs);
  glDeleteShader(fs);
}
