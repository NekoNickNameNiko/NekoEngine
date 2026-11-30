#pragma once

// GLFW
//#include <GLFW/glfw3.h>
//
//#ifdef PLATFORM_WINDOWS
//    #define GLFW_EXPOSE_NATIVE_WIN32
//#elif defined(PLATFORM_LINUX)
//    #define GLFW_EXPOSE_NATIVE_X11
//#endif
//
//#include <GLFW/glfw3native.h>

#define SDL_MAIN_HANDLED
#include <SDL.h>

#include <Logs/log_macro.h>

#include <RHI/Include/helper.h>

#include <memory>

static constexpr auto FRAMES_IN_FLIGHT = 2; // TODO : Expose this later