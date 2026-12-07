#pragma once

#include <memory>

namespace RHI
{
    class IPipeline;
    class IShader;
    class IDescriptorSetLayout;
} // namespace RHI

class Material
{

    private:

        std::unique_ptr<RHI::IPipeline> m_pipeline;

        RHI::IDescriptorSetLayout* m_descriptorSetLayout;

        std::unique_ptr<RHI::IShader> m_vertexShader;
        std::unique_ptr<RHI::IShader> m_fragmentShader;

        size_t m_uniformBufferSize;

    public:
        ~Material();

        bool b_needUpdate = false;

        void SetPipeline(std::unique_ptr<RHI::IPipeline> _p);

        void SetVertexShader(std::unique_ptr<RHI::IShader> _vs);

        void SetFragmentShader(std::unique_ptr<RHI::IShader> _fs);

        void SetDescriptorSetLayout(RHI::IDescriptorSetLayout* _layout);

        void SetUniformBufferSize(size_t _size);
        RHI::IPipeline* GetPipeline();

        RHI::IShader* GetVertexShader();

        RHI::IShader* GetFragmentShader();

        RHI::IDescriptorSetLayout* GetDescriptorSetLayout();

        size_t GetUniformBufferSize() const;
};
