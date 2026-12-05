#include <Resources/material_instance.h>

MaterialInstance::MaterialInstance(Material& _material, std::vector<std::unique_ptr<RHI::IUniformBuffer>> _ubos)
	: parentMaterial(_material), m_framesBuffer(std::move(_ubos))
{
}

void MaterialInstance::SetTexture(const std::string& _name, Texture _texture)
{
}

void MaterialInstance::SetFloat(const std::string& _name, float _value)
{
}

void MaterialInstance::SetVec3(const std::string& _name, const Math::Vector3& _value)
{
}

Material& MaterialInstance::GetParentMaterial() const
{
	return parentMaterial;
}
const std::vector<std::unique_ptr<RHI::IUniformBuffer>>& MaterialInstance::GetFrameBuffers() const
{
	return m_framesBuffer;
}

RHI::IUniformBuffer* MaterialInstance::GetFrameBuffer(uint32_t frame) const
{
	return m_framesBuffer[frame].get();
}