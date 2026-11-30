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

        std::unique_ptr<RHI::IPipeline> m_pipeline;

        RHI::IDescriptorSetLayout* m_descriptorSetLayout;

        std::unique_ptr<RHI::IShader> m_vertexShader;
        std::unique_ptr<RHI::IShader> m_fragmentShader;

        size_t m_uniformBufferSize;

    public:

        bool b_needUpdate = false;

        void SetPipeline(std::unique_ptr<RHI::IPipeline> _p)
        {
            m_pipeline = std::move(_p);
            b_needUpdate = true;
        }

        void SetVertexShader(std::unique_ptr<RHI::IShader> _vs)
        {
            m_vertexShader = std::move(_vs);
            b_needUpdate = true;
        }

        void SetFragmentShader(std::unique_ptr<RHI::IShader> _fs)
        {
            m_fragmentShader = std::move(_fs);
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

        RHI::IPipeline* GetPipeline() { return m_pipeline.get(); }

        RHI::IShader* GetVertexShader() { return m_vertexShader.get(); }

        RHI::IShader* GetFragmentShader() { return m_fragmentShader.get(); }

        RHI::IDescriptorSetLayout* GetDescriptorSetLayout() { return m_descriptorSetLayout; }

        size_t GetUniformBufferSize() const { return m_uniformBufferSize; }
};
