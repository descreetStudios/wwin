#pragma once

#if defined(_WIN32) && !defined(GLFW_EXPOSE_NATIVE_WIN32)
#define GLFW_EXPOSE_NATIVE_WIN32
#endif

#include "glfw.hpp"

#include <GLFW/glfw3native.h>
