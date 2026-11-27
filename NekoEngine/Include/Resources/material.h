#pragma once

namespace RHI
{
    class IPipeline;
    class IShader;
    class IDescriptorSetLayout;
} // namespace RHI

class Material
{

    private:

        RHI::IPipeline* m_pipeline;

        RHI::IDescriptorSetLayout* m_descriptorSetLayout;

        RHI::IShader* m_vertexShader;
        RHI::IShader* m_fragmentShader;

        size_t m_uniformBufferSize;

    public:

        bool b_needUpdate = false;

        void SetPipeline(RHI::IPipeline* _p)
        {
            m_pipeline = _p;
            b_needUpdate = true;
        }

        void SetVertexShader(RHI::IShader* _vs)
        {
            m_vertexShader = _vs;
            b_needUpdate = true;
        }

        void SetFragmentShader(RHI::IShader* _fs)
        {
            m_fragmentShader = _fs;
            b_needUpdate = true;
        }

        void SetDescriptorSetLayout(RHI::IDescriptorSetLayout* _layout)
        {
            m_descriptorSetLayout = _layout;
            b_needUpdate = true;
        }

        void SetUniformBufferSize(size_t _size)
        {
            m_uniformBufferSize = _size;
            b_needUpdate = true;
        }

        RHI::IPipeline* GetPipeline() { return m_pipeline; }

        RHI::IShader* GetVertexShader() { return m_vertexShader; }

        RHI::IShader* GetFragmentShader() { return m_fragmentShader; }

        RHI::IDescriptorSetLayout* GetDescriptorSetLayout() { return m_descriptorSetLayout; }

        size_t GetUniformBufferSize() const { return m_uniformBufferSize; }
};
