# Vulkan Backend Notes

This document describes the Vulkan-specific implementation details for the
NekoEngine RHI. It complements `docs/rhi_contract.md` (the API-agnostic
contract).

Read `rhi_contract.md` first. This file only covers what is **different** on
Vulkan.

---

## 1. Dynamic rendering (Vulkan 1.3)

The RHI uses dynamic rendering (`VK_KHR_dynamic_rendering`, core in 1.3)
instead of `VkRenderPass` / `VkFramebuffer`. `BeginRendering` /
`EndRendering` map to:

- `vkCmdBeginRendering` / `vkCmdEndRendering`.

The `RenderingDesc` provides color and depth attachments with their target
`ITextureView*`. The backend extracts `VkImageView` via `Helper::As<TextureViewVulkan>`.

No `VkRenderPass` is created. This simplifies the swapchain resize path
(no need to recreate render passes).

## 2. Layout transitions

`ICommandBuffer::TransitionTexture(tex, from, to)` maps to a
`VkImageMemoryBarrier` submitted via `vkCmdPipelineBarrier`. The
`ResourceState` enum maps to `VkImageLayout`:

| RHI ResourceState       | VkImageLayout                    |
|-------------------------|----------------------------------|
| `NK_UNDEFINED`          | `VK_IMAGE_LAYOUT_UNDEFINED`      |
| `NK_COLOR_ATTACHMENT`   | `VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL` |
| `NK_DEPTH_ATTACHMENT`   | `VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL` |
| `NK_SHADER_READ`        | `VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL` |
| `NK_TRANSFER_SRC`       | `VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL` |
| `NK_TRANSFER_DST`       | `VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL` |
| `NK_PRESENT`            | `VK_IMAGE_LAYOUT_PRESENT_SRC_KHR` |

## 3. Descriptor sets

### 3.1 Allocation

`CreateDescriptorSet` calls `vkAllocateDescriptorSets`. The
`VkDescriptorSetLayout` is obtained via
`Helper::As<DescriptorSetLayoutVulkan>(layout)->GetHandle()`.

### 3.2 Write list → `VkWriteDescriptorSet`

The `DescriptorWriteList` is translated into a `std::vector<VkWriteDescriptorSet>`.
For each `DescriptorWrite`:

- `NK_UNIFORM_BUFFER` / `NK_STORAGE_BUFFER`: fill `VkDescriptorBufferInfo`,
  set `pBufferInfo`.
- `NK_COMBINED_IMAGE_SAMPLER`: fill `VkDescriptorImageInfo` with both sampler
  and view, set `pImageInfo`.
- `NK_SAMPLED_IMAGE`: fill `VkDescriptorImageInfo` with view (no sampler),
  set `pImageInfo`.
- `NK_SAMPLER`: fill `VkDescriptorImageInfo` with sampler (no view), set
  `pImageInfo`.

**Critical:** the `VkDescriptorBufferInfo` and `VkDescriptorImageInfo` arrays
must live until `vkUpdateDescriptorSets` is called. Do **not** use local
variables inside a loop — pre-allocate vectors of size `n` (where `n` is the
number of writes).

### 3.3 `pBufferInfo` vs `pImageInfo`

Only **one** of `pBufferInfo`, `pImageInfo`, `pTexelBufferView` may be non-null
in a `VkWriteDescriptorSet`. Do **not** set `pBufferInfo` unconditionally at
the end of the loop — it overwrites `pImageInfo` for image types.

### 3.4 `NK_COMBINED_IMAGE_SAMPLER`

Vulkan natively supports combined image/sampler descriptors. The
`VkDescriptorImageInfo` contains both `sampler` and `imageView`.

### 3.5 Array bindings

Not supported yet. `descriptorCount` must be `1` per `DescriptorWrite`. If
`descriptorCount > 1`, log an error and abort.

## 4. Buffers

### 4.1 Memory properties

`VkMemoryPropertyFlags` mapping:

| RHI MemoryProperty      | Vulkan flag                    |
|-------------------------|--------------------------------|
| `NK_HOST_VISIBLE`       | `VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT` |
| `NK_HOST_COHERENT`      | `VK_MEMORY_PROPERTY_HOST_COHERENT_BIT` |

`FindMemoryType` iterates `VkPhysicalDeviceMemoryProperties::memoryTypes` and
picks the first one satisfying `(typeFilter & (1 << i)) && (flags & properties) == properties`.

### 4.2 `vkMapMemory` rules

- `vkMapMemory(memory, 0, size, 0, &mapped)` maps the whole buffer.
- **Do not map twice** — `VK_ERROR_MEMORY_MAP_FAILED` or validation error
  (`VUID-vkMapMemory-memory-00678`).
- If `persistentMap == true`, map at creation and keep mapped until
  destruction. The destructor must call `vkUnmapMemory`.
- If `persistentMap == false`, do not map. `Update()` must log an error.

### 4.3 Staging upload

For `NK_VERTEX` / `NK_INDEX` buffers with `initialData != nullptr`:

1. Create a staging `VkBuffer` with `VK_BUFFER_USAGE_TRANSFER_SRC_BIT` and
   `VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT`.
2. Map, `memcpy`, unmap.
3. Create the target buffer with `VK_BUFFER_USAGE_TRANSFER_DST_BIT | <usage>` and
   `VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT`.
4. `CopyBuffer` (via a one-time command buffer).
5. Destroy staging.

### 4.4 `vkBindBufferMemory` must be checked

Always check the return value of `vkBindBufferMemory`. Failure is fatal.

## 5. Swapchain

### 5.1 Images

`vkGetSwapchainImagesKHR` returns `VkImage` handles owned by the swapchain.
The backend wraps each in a `TextureVulkan` with `ownsImage = false`. The
destructor **must not** call `vkDestroyImage` or `vkFreeMemory` on these.

Only the `VkImageView` (in `TextureViewVulkan`) is owned by the RHI.

### 5.2 `vkAcquireNextImageKHR`

Acquire returns the image index. The image is in `VK_IMAGE_LAYOUT_UNDEFINED`
at the start of the frame. The Renderer must transition it.

### 5.3 `vkQueuePresentKHR`

Before calling `vkQueuePresentKHR`, the image must be in
`VK_IMAGE_LAYOUT_PRESENT_SRC_KHR`. Transition via `TransitionTexture` with
`NK_PRESENT`.

### 5.4 Semaphores

- **Image available**: signaled by `vkAcquireNextImageKHR`, waited by the
  submit.
- **Render finished**: signaled by the submit, waited by `vkQueuePresentKHR`.

`FRAMES_IN_FLIGHT` of each. Recreate on swapchain resize.

## 6. Pipeline

### 6.1 Vertex input

`VertexLayout` (RHI) → `VkPipelineVertexInputStateCreateInfo`:

- `bindings` → `VkVertexInputBindingDescription[]`.
- `attributes` → `VkVertexInputAttributeDescription[]`.
- `VertexFormat` → `VkFormat` via `Helper::ToVK(VertexFormat)`.

The arrays must live until `vkCreateGraphicsPipelines` returns.

### 6.2 `NK_COMBINED_IMAGE_SAMPLER` shader binding

GLSL uses `layout(binding = 0) uniform sampler2D tex;` for combined samplers.
The descriptor set layout has `VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER`.

## 7. Validation layers

Validation layers are enabled in debug builds. Common messages to expect:

- `VUID-vkMapMemory-memory-00678`: double map.
- `VUID-VkDescriptorBufferInfo-range-00342`: range > buffer size.
- `VUID-vkCmdBindVertexBuffers-pBuffers-parameter`: null `VkBuffer`.

These indicate RHI contract violations. See `rhi_contract.md` for the rules.

## 8. Known Vulkan-specific issues

- `PipelineVulkan::CreatePipeline` reads `_desc.vertexLayout` — verify the
  `VkVertexInputBindingDescription` / `VkVertexInputAttributeDescription`
  vectors stay alive until `vkCreateGraphicsPipelines` returns.
- `DescriptorSetVulkan` writes `VkWriteDescriptorSet` per `DescriptorWrite`.
  Make sure the intermediate vectors (`bufferInfos`, `imageInfos`,
  `descriptorWrites`) are sized to `writes.size()` upfront (not `push_back`
  without `reserve`).