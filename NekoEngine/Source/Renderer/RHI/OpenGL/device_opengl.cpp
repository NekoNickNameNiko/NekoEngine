#include <RHI/OpenGL/device_opengl.h>
#include <RHI/OpenGL/surface_opengl.h>
#include <RHI/OpenGL/fence_opengl.h>
#include <RHI/OpenGL/semaphore_opengl.h>
#include <RHI/OpenGL/swapchain_opengl.h>
#include <RHI/OpenGL/command_buffer_opengl.h>
#include <RHI/OpenGL/command_pool_opengl.h>
#include <RHI/OpenGL/buffer_opengl.h>
#include <RHI/OpenGL/descriptor_set_layout_opengl.h>
#include <RHI/OpenGL/descriptor_sets_opengl.h>
#include <RHI/OpenGL/descriptor_pool_opengl.h>
#include <RHI/OpenGL/pipeline_opengl.h>
#include <RHI/OpenGL/shader_opengl.h>
#include <RHI/Include/i_type.h>
#include <Logs/log.h>
#include <set>

// TODO : suspicious include, make in global?
#include <RHI/Include/helper.h>
#include <map>

DEFINE_LOG_CATEGORY(LogRHIDeviceOpenGL)
