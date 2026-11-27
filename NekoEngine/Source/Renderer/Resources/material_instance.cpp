#include <Resources/material_instance.h>

MaterialInstance::MaterialInstance(Material& _material, std::vector<RHI::IBuffer*> _ubos)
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
std::vector<RHI::IBuffer*> MaterialInstance::GetFrameBuffers() const
{
	return m_framesBuffer;
}
