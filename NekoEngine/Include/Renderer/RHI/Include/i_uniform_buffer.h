#pragma once

namespace RHI
{
	class IUniformBuffer
	{
	public:
		virtual ~IUniformBuffer() = default;

		virtual void Update(const void* _data, size_t _size) = 0;
	};
}