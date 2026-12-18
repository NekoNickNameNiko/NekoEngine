#include <RHI/Vulkan/pipeline_vulkan.h>
#include <RHI/Vulkan/shader_vulkan.h>
#include <RHI/Vulkan/device_vulkan.h>
#include <RHI/Vulkan/swapchain_vulkan.h>
#include <RHI/Vulkan/descriptor_set_layout_vulkan.h>
#include <RHI/Vulkan/command_buffer_vulkan.h>
#include <RHI/Include/i_type.h>
#include <RHI/Vulkan/helper_vulkan.h>
#include <RHI/Vulkan/vulkan_pch.h>
#include <Logs/log.h>
#include <array>

DEFINE_LOG_CATEGORY(LogRHIPipelineVulkan)

RHI::PipelineVulkan::PipelineVulkan(DeviceVulkan& _device, const GraphicsPipelineDesc& _graphDesc) : device(_device)
{
    if (_graphDesc.vertexShader == nullptr || _graphDesc.fragmentShader == nullptr)
    {
        LOG(logFatal, LogRHIPipelineVulkan, "Shaders must be set before creating the pipeline!");
    }

    ShaderVulkan* vertexShader      = Helper::As<ShaderVulkan>(_graphDesc.vertexShader);
    ShaderVulkan* fragmentShader    = Helper::As<ShaderVulkan>(_graphDesc.fragmentShader);
    shaderStages                    = vertexShader->GetStage() | fragmentShader->GetStage();
    VkShaderStageFlagBits vertStage = Helper::ToVKStageBit(vertexShader->GetStage());
    VkShaderStageFlagBits fragStage = Helper::ToVKStageBit(fragmentShader->GetStage());

    LOG(logTemp, LogRHIPipelineVulkan, "Creating Vertex Shader for pipeline...");
    VkPipelineShaderStageCreateInfo vertexStageInfo{};
    vertexStageInfo.sType  = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    vertexStageInfo.stage  = vertStage;
    vertexStageInfo.module = vertexShader->GetModule();
    vertexStageInfo.pName  = vertexShader->GetEntryPoint().c_str();

    LOG(logTemp, LogRHIPipelineVulkan, "Creating Fragment Shader for pipeline...");
    VkPipelineShaderStageCreateInfo fragmentStageInfo{};
    fragmentStageInfo.sType  = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    fragmentStageInfo.stage  = fragStage;
    fragmentStageInfo.module = fragmentShader->GetModule();
    fragmentStageInfo.pName  = fragmentShader->GetEntryPoint().c_str();

    LOG(logTemp, LogRHIPipelineVulkan, "Creating constant push for pipeline...");
    VkPushConstantRange constantRange{ .stageFlags = Helper::ToVK(shaderStages), .offset = 0u, .size = kMaxPushSize };

    LOG(logTemp, LogRHIPipelineVulkan, "Creating graphics pipeline...");
    VkPipelineShaderStageCreateInfo shaderStages[] = { vertexStageInfo, fragmentStageInfo };

    // Vertex input
    VertexLayout vertexDesc        = _graphDesc.vertexLayout;
    size_t       vertexBindingSize = vertexDesc.bindings.size();

    std::vector<VkVertexInputBindingDescription>   bindingDescriptions(vertexBindingSize);

    for (size_t i = 0; i < vertexBindingSize; ++i)
    {
        VertexBinding binding            = vertexDesc.bindings[i];
        bindingDescriptions[i].binding   = binding.binding;
        bindingDescriptions[i].stride    = binding.stride;
        bindingDescriptions[i].inputRate = Helper::ToVK(binding.inputRate);
    }

    size_t vertexAttributeSize = vertexDesc.attributes.size();

    std::vector<VkVertexInputAttributeDescription> attributeDescriptions(vertexAttributeSize);

    for (size_t i = 0; i < vertexAttributeSize; ++i)
    {
        VertexAttribute attribute         = vertexDesc.attributes[i];
        attributeDescriptions[i].binding  = attribute.binding;
        attributeDescriptions[i].location = attribute.location;
        attributeDescriptions[i].format   = Helper::ToVK(attribute.format);
        attributeDescriptions[i].offset   = attribute.offset;
    }

    VkPipelineVertexInputStateCreateInfo vertexInputInfo{};
    vertexInputInfo.sType                           = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    vertexInputInfo.vertexBindingDescriptionCount   = static_cast<uint32_t>(bindingDescriptions.size());
    vertexInputInfo.vertexAttributeDescriptionCount = static_cast<uint32_t>(attributeDescriptions.size());
    vertexInputInfo.pVertexBindingDescriptions      = bindingDescriptions.data();
    vertexInputInfo.pVertexAttributeDescriptions    = attributeDescriptions.data();

    // Input assembly
    // VK_PRIMITIVE_TOPOLOGY_POINT_LIST: points from vertices
    // VK_PRIMITIVE_TOPOLOGY_LINE_LIST: line from every 2 vertices without reuse
    // VK_PRIMITIVE_TOPOLOGY_LINE_STRIP: the end vertex of every line is used as start vertex for the next line
    // VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST: triangle from every 3 vertices without reuse
    // VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP: the second and third vertex of every triangle are used as first two vertices of the next triangle

    VkPipelineInputAssemblyStateCreateInfo inputAssembly{};
    inputAssembly.sType                  = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    inputAssembly.topology               = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    inputAssembly.primitiveRestartEnable = VK_FALSE;

    // Rasterizer
    VkPipelineRasterizationStateCreateInfo rasterizer{};
    rasterizer.sType                   = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    rasterizer.depthClampEnable        = VK_FALSE;
    rasterizer.rasterizerDiscardEnable = VK_FALSE;
    // The polygonMode determines how fragments are generated for geometry. The following modes are available:
    // VK_POLYGON_MODE_FILL: fill the area of the polygon with fragments
    // VK_POLYGON_MODE_LINE: polygon edges are drawn as lines
    // VK_POLYGON_MODE_POINT: polygon vertices are drawn as points
    rasterizer.polygonMode             = VK_POLYGON_MODE_FILL;
    rasterizer.lineWidth               = 1.0f;
    rasterizer.cullMode                = VK_CULL_MODE_BACK_BIT;
    rasterizer.frontFace               = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    rasterizer.depthBiasEnable         = VK_FALSE;
    rasterizer.depthBiasConstantFactor = 0.0f; // Optional
    rasterizer.depthBiasClamp          = 0.0f; // Optional
    rasterizer.depthBiasSlopeFactor    = 0.0f; // Optional

    // Multisampling
    VkPipelineMultisampleStateCreateInfo multisampling{};
    multisampling.sType                 = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisampling.sampleShadingEnable   = VK_FALSE;
    multisampling.rasterizationSamples  = VK_SAMPLE_COUNT_1_BIT;
    multisampling.minSampleShading      = 1.0f;     // Optional
    multisampling.pSampleMask           = nullptr;  // Optional
    multisampling.alphaToCoverageEnable = VK_FALSE; // Optional
    multisampling.alphaToOneEnable      = VK_FALSE; // Optional

    // Color blending
    VkPipelineColorBlendAttachmentState colorBlendAttachment{};
    colorBlendAttachment.colorWriteMask      = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    colorBlendAttachment.blendEnable         = VK_FALSE;
    colorBlendAttachment.srcColorBlendFactor = VK_BLEND_FACTOR_ONE;  // Optional
    colorBlendAttachment.dstColorBlendFactor = VK_BLEND_FACTOR_ZERO; // Optional
    colorBlendAttachment.colorBlendOp        = VK_BLEND_OP_ADD;      // Optional
    colorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;  // Optional
    colorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO; // Optional
    colorBlendAttachment.alphaBlendOp        = VK_BLEND_OP_ADD;      // Optional

    VkPipelineColorBlendStateCreateInfo colorBlending{};
    colorBlending.sType             = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    colorBlending.logicOpEnable     = VK_FALSE;
    colorBlending.logicOp           = VK_LOGIC_OP_COPY;
    colorBlending.attachmentCount   = 1;
    colorBlending.pAttachments      = &colorBlendAttachment;
    colorBlending.blendConstants[0] = 0.0f;
    colorBlending.blendConstants[1] = 0.0f;
    colorBlending.blendConstants[2] = 0.0f;
    colorBlending.blendConstants[3] = 0.0f;

    // Dynamic state
    std::vector<VkDynamicState> dynamicStates = { VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR };

    VkPipelineDynamicStateCreateInfo dynamicState{};
    dynamicState.sType             = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    dynamicState.dynamicStateCount = static_cast<uint32_t>(dynamicStates.size());
    dynamicState.pDynamicStates    = dynamicStates.data();

    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType                  = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount         = 1;
    pipelineLayoutInfo.pPushConstantRanges    = &constantRange;
    pipelineLayoutInfo.pushConstantRangeCount = 1;
    pipelineLayoutInfo.pSetLayouts            = Helper::As<DescriptorSetLayoutVulkan>(_graphDesc.layout)->GetHandle();

    if (vkCreatePipelineLayout(device.GetHandle(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIPipelineVulkan, "Failed to create pipeline layout!");
    }

    VkFormat colorFormat = Helper::ToVK(_graphDesc.colorFormats[0]);

    VkPipelineDepthStencilStateCreateInfo ds{};
    ds.sType            = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;
    ds.depthTestEnable  = VK_TRUE;
    ds.depthWriteEnable = VK_TRUE;
    ds.depthCompareOp   = VK_COMPARE_OP_LESS;

    VkPipelineRenderingCreateInfo renderingInfo{};
    renderingInfo.sType                   = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
    renderingInfo.pNext                   = VK_NULL_HANDLE;
    renderingInfo.colorAttachmentCount    = 1;
    renderingInfo.pColorAttachmentFormats = &colorFormat;
    renderingInfo.depthAttachmentFormat   = Helper::ToVK(_graphDesc.depthFormat); // depth_format
    renderingInfo.stencilAttachmentFormat = Helper::ToVK(_graphDesc.stencilFormat);

    VkPipelineViewportStateCreateInfo viewportState{};
    viewportState.sType         = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewportState.viewportCount = 1;
    viewportState.pViewports    = VK_NULL_HANDLE;
    viewportState.scissorCount  = 1;
    viewportState.pScissors     = VK_NULL_HANDLE;

    VkGraphicsPipelineCreateInfo pipelineInfo{};
    pipelineInfo.sType      = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipelineInfo.stageCount = 2;
    pipelineInfo.pStages    = shaderStages;

    pipelineInfo.pVertexInputState   = &vertexInputInfo;
    pipelineInfo.pInputAssemblyState = &inputAssembly;
    pipelineInfo.pViewportState      = &viewportState; // Viewport is dynamics
    pipelineInfo.pRasterizationState = &rasterizer;
    pipelineInfo.pMultisampleState   = &multisampling;
    pipelineInfo.pDepthStencilState  = &ds; // Optional
    pipelineInfo.pColorBlendState    = &colorBlending;
    pipelineInfo.pDynamicState       = &dynamicState;
    pipelineInfo.layout              = pipelineLayout;
    pipelineInfo.pNext               = &renderingInfo;
    pipelineInfo.renderPass          = VK_NULL_HANDLE;
    // pipelineInfo.renderPass          = renderPass->Get_API_Vulkan()->GetVulkanRenderPassHandle(); // depreciated
    pipelineInfo.subpass            = 0;
    pipelineInfo.basePipelineHandle = VK_NULL_HANDLE; // Optional
    pipelineInfo.basePipelineIndex  = -1;             // Optional

    if (vkCreateGraphicsPipelines(device.GetHandle(), VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &graphicsPipeline) != VK_SUCCESS)
    {
        LOG(logFatal, LogRHIPipelineVulkan, "Failed to create graphics pipeline!");
    }
}

RHI::PipelineVulkan::~PipelineVulkan()
{
    LOG(logInfo, LogRHIPipelineVulkan, "Pipeline destroy");
    vkDestroyPipeline(device.GetHandle(), graphicsPipeline, nullptr);
    vkDestroyPipelineLayout(device.GetHandle(), pipelineLayout, nullptr);
}

RHI::ShaderStage RHI::PipelineVulkan::GetShaderStages() const
{
    return shaderStages;
}

VkPipeline_T* RHI::PipelineVulkan::GetGraphics() const
{
    return graphicsPipeline;
}

VkPipelineLayout_T* RHI::PipelineVulkan::GetLayout() const
{
    return pipelineLayout;
}
