#include <Resources/material_instance.h>
#include <RHI/Include/i_buffer.h>

MaterialInstance::MaterialInstance(Material& _material, std::vector<std::unique_ptr<RHI::IBuffer>> _ubos)
	: parentMaterial(_material), m_framesBuffer(std::move(_ubos))
{
}

MaterialInstance::~MaterialInstance()
{
	for (std::unique_ptr<RHI::IBuffer>& v : m_framesBuffer)
	{
		v.reset();
	}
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
const std::vector<std::unique_ptr<RHI::IBuffer>>& MaterialInstance::GetFrameBuffers() const
{
	return m_framesBuffer;
}

RHI::IBuffer* MaterialInstance::GetFrameBuffer(uint32_t frame) const
{
	return m_framesBuffer[frame].get();
}