#pragma once

#include <matrix4.h>
using namespace Math;

#ifdef FORCE_ALIGNED_TYPES
#define ALIGN16 alignas(16)
#define ALIGN8 alignas(8)
#define ALIGN4 alignas(4)
#else
#define ALIGN16
#define ALIGN8
#define ALIGN4
#endif

struct Vertex
{
    Vector2 pos;
    Vector3 color;
};

struct UniformBufferObject
{
    ALIGN16 Matrix4 model;
    ALIGN16 Matrix4 view;
    ALIGN16 Matrix4 proj;
};

namespace RHI
{
  enum class Result
  {
    Success,
    NeedResize,
    Error
  };

  enum class RHI_API
  {
    Vulkan,
    None
  };
} // namespace RHI
