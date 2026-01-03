cmake_minimum_required(VERSION 3.20)
project(graphicsplusplus LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(glad STATIC
  external/glad/src/gl.c)

target_include_directories(glad PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include
)

add_executable(rect src/main.cpp)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GLFW3 REQUIRED glfw3)

target_include_directories(rect PRIVATE ${GLFW3_INCLUDE_DIRS})
target_link_directories(rect PRIVATE ${GLFW3_INCLUDE_DIRS})

find_package(OpenGL REQUIRED)

target_link_libraries(rect PRIVATE
  glad
  ${GLFW3_LIBRARIES}
  OpenGL::GL
  dl
)
