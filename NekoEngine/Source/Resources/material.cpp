#include <Resources/material.h>
#include <RHI/Include/i_shader.h>
#include <RHI/Include/i_pipeline.h>

Material::~Material()
{
    m_pipeline.reset();
    m_vertexShader.reset();
    m_fragmentShader.reset();
}

void Material::SetPipeline(std::unique_ptr<RHI::IPipeline> _p)
{
    m_pipeline   = std::move(_p);
    b_needUpdate = true;
}

void Material::SetVertexShader(std::unique_ptr<RHI::IShader> _vs)
{
    m_vertexShader = std::move(_vs);
    b_needUpdate   = true;
}

void Material::SetFragmentShader(std::unique_ptr<RHI::IShader> _fs)
{
    m_fragmentShader = std::move(_fs);
    b_needUpdate     = true;
}

void Material::SetDescriptorSetLayout(RHI::IDescriptorSetLayout* _layout)
{
    m_descriptorSetLayout = _layout;
    b_needUpdate          = true;
}

void Material::SetUniformBufferSize(size_t _size)
{
    m_uniformBufferSize = _size;
    b_needUpdate        = true;
}

RHI::IPipeline* Material::GetPipeline()
{
    return m_pipeline.get();
}

RHI::IShader* Material::GetVertexShader()
{
    return m_vertexShader.get();
}

RHI::IShader* Material::GetFragmentShader()
{
    return m_fragmentShader.get();
}

RHI::IDescriptorSetLayout* Material::GetDescriptorSetLayout()
{
    return m_descriptorSetLayout;
}

size_t Material::GetUniformBufferSize() const
{
    return m_uniformBufferSize;
}
