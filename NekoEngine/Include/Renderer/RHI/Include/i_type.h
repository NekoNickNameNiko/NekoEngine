#pragma once

#include <matrix4.h>
using namespace Math;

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
}