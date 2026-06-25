#pragma once

namespace RHI
{
    class IPipeline;
    class IShader;
    class IDescriptorSetLayout;
} // namespace RHI

class Material
{
        RHI::IPipeline* pipeline;
        RHI::IDescriptorSetLayout* descriptorSetLayout;
        RHI::IShader* vertexShader;
        RHI::IShader* fragmentShader;
        size_t uniformBufferSize;

    public:

        void SetPipeline(RHI::IPipeline* _p) { pipeline = _p; }

        void SetVertexShader(RHI::IShader* _vs) { vertexShader = _vs; }

        void SetFragmentShader(RHI::IShader* _fs) { fragmentShader = _fs; }
        
        void SetDescriptorSetLayout(RHI::IDescriptorSetLayout* _layout) { descriptorSetLayout = _layout; }

        void SetUniformBufferSize(size_t _size) { uniformBufferSize = _size; }

        RHI::IPipeline* GetPipeline() { return pipeline; }

        RHI::IShader* GetVertexShader() { return vertexShader; }

        RHI::IShader* GetFragmentShader() { return fragmentShader; }

        RHI::IDescriptorSetLayout* GetDescriptorSetLayout() { return descriptorSetLayout; }

        size_t GetUniformBufferSize() const { return uniformBufferSize; }
};
