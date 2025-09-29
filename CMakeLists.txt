cmake_minimum_required(VERSION 3.22)
project(OpenGL_FreeGLUT_VSCode CXX)

set(CMAKE_CXX_STANDARD 17)

list(APPEND CMAKE_PREFIX_PATH "C:/msys64/mingw64")

find_package(OpenGL REQUIRED)

add_executable(freeglut_demo src/main.cpp)

target_link_libraries(freeglut_demo PRIVATE OpenGL::GL freeglut opengl32 glu32)
