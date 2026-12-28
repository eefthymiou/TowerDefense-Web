#ifndef COMMON_GL_H
#define COMMON_GL_H

#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif

#ifdef __EMSCRIPTEN__
#include <GL/glew.h>
#else
#include <GL/glew.h>
#endif

#endif
