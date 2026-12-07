#pragma once
#include <unordered_map>

#include <vector3.h>
#include <RHI/Include/i_uniform_buffer.h>
#include <Resources/texture.h>

#include <vector>

class Material;
class Texture;


class MaterialInstance
{
	Material& parentMaterial;

	struct MaterialInstanceOverrideData
	{
		std::unordered_map<std::string, float> floats;
		std::unordered_map<std::string, Math::Vector3> vec3s;
		std::unordered_map<std::string, Texture> textures;
	} m_overridesData;

	std::vector<std::unique_ptr<RHI::IUniformBuffer>> m_framesBuffer;
public:

	MaterialInstance(Material& _material, std::vector<std::unique_ptr<RHI::IUniformBuffer>> _ubos);
	~MaterialInstance();
	void SetTexture(const std::string& _name, Texture _texture);
	void SetFloat(const std::string& _name, float _value);
	void SetVec3(const std::string& _name, const Math::Vector3& _value);

	Material& GetParentMaterial() const;
	const std::vector<std::unique_ptr<RHI::IUniformBuffer>>& GetFrameBuffers() const;
	RHI::IUniformBuffer* GetFrameBuffer(uint32_t frame) const;
};