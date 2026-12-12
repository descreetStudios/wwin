#pragma once

#if defined(_WIN32)
#define GLFW_EXPOSE_NATIVE_WIN32
#elif defined(__APPLE__)
#define GLFW_EXPOSE_NATIVE_COCOA
#elif defined(__ANDROID__)
#define GLFW_EXPOSE_NATIVE_ANDROID
#else
#if defined(WWIN_USE_X11)
#define GLFW_EXPOSE_NATIVE_X11
#endif
#if defined(WWIN_USE_WAYLAND)
#define GLFW_EXPOSE_NATIVE_WAYLAND
#endif
#endif

#include "glfw.hpp"

#include <GLFW/glfw3native.h>
