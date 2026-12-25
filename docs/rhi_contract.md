# NekoEngine — RHI Contract

This document describes the invariants and responsibilities that every RHI
backend (Vulkan, D3D11, D3D12, OpenGL, ...) must respect, and the guarantees
that the RHI offers to the code above it (Renderer, ResourceManager, gameplay
code).

It is **API-agnostic**. For backend-specific implementation notes (Vulkan
layout transitions, D3D12 descriptor heaps, etc.), see `backends/<api>_notes.md`.

If you are implementing a new backend, read this **before** writing a single
line of code. If you are using the RHI from higher-level code, read this to
know what you can and cannot rely on.

---

## 1. Ownership rules

### 1.1 Factories return `std::unique_ptr<IXxx>`

Every resource is created by `IDevice` and returned as a `std::unique_ptr` to
its interface. The caller owns the resource.

```cpp
auto tex = device->CreateTexture(desc);   // caller owns
auto buf = device->CreateBuffer(desc);    // caller owns
```

The backend must **never** keep a reference to a resource after returning it,
unless explicitly documented (see §1.3).

### 1.2 Non-owning pointers returned by methods

Methods like `ISwapchain::GetCurrentTexture()`, `ITexture::GetDefaultView()`,
`IRenderTarget::GetColorTexture()` return **non-owning** pointers. The caller
must **never**:

- `delete` them,
- wrap them in a `std::unique_ptr`,
- store them beyond the lifetime of the owner.

The owner (swapchain, texture, render target) is responsible for their lifetime.

### 1.3 Shared / cached resources

`DescriptorLayoutCache::GetOrCreate()` returns a **non-owning** pointer. The
cache owns the layout. The cache must outlive every consumer:

- `GraphicsPipelineDesc::layout`
- `Material::SetDescriptorSetLayout()`
- any `IDescriptorSetLayout*` stored elsewhere.

**Do not call `DescriptorLayoutCache::Clear()` while any pipeline, material, or
descriptor set still references a layout from that cache.**

### 1.4 Swapchain resources

`ISwapchain::GetCurrentTexture()` returns a non-owning `ITexture*`. The
underlying GPU resource is owned by the swapchain and is **never** destroyed by
the RHI directly. Only the swapchain's destruction releases it.

The backend's wrapper for a swapchain image must have its destructor **skip**
destroying the underlying GPU resource. Only the view / wrapper metadata is
destroyed by the RHI.

---

## 2. Lifetime contracts

### 2.1 `IDevice` outlives everything

The `IDevice` must outlive every resource it created. Destroying the device
while resources are still alive is **undefined behavior**.

### 2.2 `DescriptorLayoutCache` lifetime

The cache (owned by `Renderer`) must outlive all pipelines, materials, and
descriptor sets that reference its layouts. Destroy it in `Renderer::Finalize()`
**after** everything else.

### 2.3 `MaterialInstance` vs `Material`

A `MaterialInstance` references its `Material`. Destroy the instance **before**
the material. The renderer's `DestroyMaterialInstance()` / `DestroyMaterial()`
must enforce this order (or document that the caller is responsible).

### 2.4 `DescriptorSet` vs referenced resources

An `IDescriptorSet` holds GPU handles that point to buffers, textures, and
samplers. **The resources it references must outlive the descriptor set.** The
RHI does not enforce this — it's the caller's job (usually the ResourceManager)
to keep resources alive as long as their descriptor sets exist.

### 2.5 Frame resources

Per-frame resources (command pools, command buffers, fences, semaphores) are
owned by the `Renderer::FrameContext[FRAMES_IN_FLIGHT]`. They are recreated on
resize. The backend must handle `WaitIdle()` before destroying them.

---

## 3. Buffer rules

### 3.1 `size` vs `initialDataSize`

- `BufferDesc::size` — the **size of the GPU buffer**, in bytes. Always required.
- `BufferDesc::initialDataSize` — how many bytes to copy from `initialData` at
  creation time. **Optional.**

Convention:

- If `initialData != nullptr && initialDataSize == 0`, treat as
  `initialDataSize = size` (copy the whole buffer).
- If `initialData == nullptr`, `initialDataSize` must be `0`.
- `initialDataSize <= size` is required.

The backend must **not** overwrite the caller's `initialDataSize`. Apply the
convention only when `initialData != nullptr && initialDataSize == 0`.

### 3.2 `Update()` contract

`IBuffer::Update(data, size)`:

- Only valid for buffers created with `MemoryProperty::NK_HOST_VISIBLE`.
- `size` must be `<= BufferDesc::size` (not `initialDataSize`).
- For non-host-visible buffers, `Update()` must log an error and do nothing
  (or assert in debug).

Buffers intended for `Update()` must be created with:

```cpp
desc.memory = MemoryProperty::NK_HOST_VISIBLE | MemoryProperty::NK_HOST_COHERENT;
desc.persistentMap = true;   // mapped at creation, stays mapped
```

### 3.3 `persistentMap`

If `persistentMap == true`, the backend maps the buffer's memory at creation
and keeps the mapped pointer valid until destruction. `Update()` does a direct
`memcpy`.

If `persistentMap == false`, the backend must not map. `Update()` is invalid
(log an error).

The destructor must release the mapping if the buffer was mapped.

### 3.4 `GetSize()` and `range`

`IBuffer::GetSize()` returns `BufferDesc::size`, **not** `initialDataSize`.

When computing a descriptor's `range` (e.g. `VkDescriptorBufferInfo::range` on
Vulkan, `D3D12_CONSTANT_BUFFER_VIEW_DESC::SizeInBytes` on D3D12, etc.):

```cpp
uint64_t effectiveRange = write.range ? write.range : (buffer->GetSize() - write.bufferOffset);
```

A `range` of `0` in `DescriptorWrite` means "the rest of the buffer from
`bufferOffset`". The computed range must satisfy
`range <= size - bufferOffset`, otherwise log an error and abort the write.

### 3.5 Vertex / index / uniform / storage

The same `IBuffer` type is used for all of them. The backend dispatches on
`BufferDesc::usage`:

- `NK_VERTEX` / `NK_INDEX`: typically device-local, upload via staging buffer
  if `initialData != nullptr`.
- `NK_UNIFORM`: typically host-visible + host-coherent + persistent map.
- `NK_STORAGE`: backend-defined (often device-local).

Multiple `usage` flags can be combined (e.g. `NK_VERTEX | NK_STORAGE`). The
backend must handle combinations where they make sense.

---

## 4. Descriptor rules

### 4.1 `DescriptorWriteList` is the only way to populate a descriptor set

`IDevice::CreateDescriptorSet(layout, pool, writeList)` is the only entry point.
No raw GPU descriptor manipulation outside the backend.

### 4.2 One `DescriptorWrite` per binding (or per array element)

For a simple binding (`descriptorCount = 1`), one `DescriptorWrite` is one
binding. For array bindings (`descriptorCount > 1`), the RHI does **not** yet
support them in a single `DescriptorWrite`. `descriptorCount` must be `1` for
now.

### 4.3 Type-dependent fields

`DescriptorWrite` uses a flat struct with all possible fields:

```cpp
struct DescriptorWrite
{
    DescriptorType type;
    uint32_t binding, arrayElement, descriptorCount;
    IBuffer*       buffer;        // for NK_UNIFORM_BUFFER, NK_STORAGE_BUFFER
    uint64_t       bufferOffset;  // "
    uint64_t       range;         // " (0 = auto)
    ITextureView*  view;          // for NK_COMBINED_IMAGE_SAMPLER, NK_SAMPLED_IMAGE
    ISampler*      sampler;       // for NK_COMBINED_IMAGE_SAMPLER, NK_SAMPLER
};
```

The backend must:

- `switch` on `type`,
- validate that the required field is non-null (log error + return if null),
- handle each `DescriptorType` in its own branch (do **not** apply a generic
  "default pointer" at the end of the loop — it would overwrite the type-
  specific fields).

### 4.4 Backend-specific descriptor storage

The backend is responsible for translating `DescriptorWriteList` into its own
descriptor representation. It must keep any intermediate structures (buffer
info, image info, writes) **alive** until the descriptor set is fully updated.

The RHI does not expose any backend-specific descriptor type to consumers.
If a consumer needs a raw handle, it must go through `Helper::As<T>` and that's
the backend's responsibility to keep valid.

### 4.5 `CombinedImageSampler` portability

On Vulkan, `NK_COMBINED_IMAGE_SAMPLER` maps to a single combined image/sampler
binding.

On D3D11 / D3D12, images and samplers live in **separate** heaps / binding
slots. A `NK_COMBINED_IMAGE_SAMPLER` write must be split into an SRV (image) and
a sampler, bound at **different** shader slots.

The RHI exposes both `NK_COMBINED_IMAGE_SAMPLER` and the split
`NK_SAMPLED_IMAGE` + `NK_SAMPLER` to let backends handle this cleanly. Shaders
must be authored accordingly (e.g. GLSL uses combined, HLSL uses split).

---

## 5. Texture rules

### 5.1 `TextureDesc::initialData`

If `initialData != nullptr`, the backend uploads the data at creation time.
`initialDataSize` must cover the full texture (or the backend must document how
sub-region upload works). This is **not** yet supported for mip chains — only
the top mip should be initialized.

### 5.2 `ITexture::GetDefaultView()`

Every `ITexture` has a default view covering the full mip chain and array
layers. It is created lazily (on first call) or eagerly (at construction). The
view is owned by the texture — callers must not destroy it.

### 5.3 Swapchain images

See §1.4. Additionally:

- Swapchain images are **not** sampled by default. They are color attachments
  and presentable.
- After `AcquireNextImage`, the image is in an undefined state. The Renderer
  must transition it to `COLOR_ATTACHMENT` before rendering and to `PRESENT`
  before presenting.
- On resize, the swapchain recreates all images and views. Any `ITextureView*`
  previously obtained is **dangling** after `Resize()`.

---

## 6. Render target rules

### 6.1 `RenderTargetDesc` is currently single-color

`RenderTargetDesc` has one `colorFormat` and one optional `depthFormat`. Multi-
attachment (MRT) is a `TODO` — do not rely on it yet.

### 6.2 Render target textures are owned by the render target

`IRenderTarget::GetColorTexture()`, `GetColorView()`, `GetDepthTexture()`,
`GetDepthView()` return non-owning pointers. The render target owns the
underlying `ITexture` / `ITextureView` objects.

### 6.3 `BeginRendering` / `EndRendering`

`ICommandBuffer::BeginRendering(const RenderingDesc&)` must:

- transition the color/depth attachments to the appropriate state for rendering,
- bind the framebuffer or set the render targets.

`EndRendering()` must:

- transition the attachments back to the appropriate state (typically
  `SHADER_READ` if the attachment will be sampled, or `PRESENT` for the
  swapchain).

### 6.4 Render passes vs dynamic rendering

Vulkan 1.3 uses dynamic rendering. Other APIs use explicit render passes or
framebuffers. The `BeginRendering` / `EndRendering` pair abstracts this. The
backend is free to use whatever mechanism is idiomatic for its API.

---

## 7. Synchronization rules

### 7.1 `ICommandBuffer::TransitionTexture`

The Renderer / backend is responsible for transitions. `ITexture` itself has
no "current state". The caller tracks the state (or the backend inserts
conservative barriers).

### 7.2 Frame-in-flight synchronization

`FRAMES_IN_FLIGHT` command pools / buffers / fences are managed by the
`Renderer`. The backend's `IDevice::Submit(cmd, swapchain, fence)` must:

- wait for the fence (or equivalent),
- submit the command buffer with the swapchain's acquire synchronization,
- signal the render-finished synchronization for the swapchain's `Present`.

### 7.3 `WaitIdle()`

`IDevice::WaitIdle()` must wait for all GPU work submitted through this device
to complete. Called before:

- destroying any resource,
- recreating the swapchain on resize,
- `IDevice` destruction.

---

## 8. Logging rules

- Every backend must define its own log category (e.g.
  `DEFINE_LOG_CATEGORY(LogRHIBufferVulkan)`).
- Resource creation failures must be logged at `logError` or `logFatal`.
- Validation errors that the backend can detect (pool out of memory, null
  handles, range exceeded) must be logged at `logError` and the operation
  aborted (no partial state).
- Do not log per-frame in hot paths (draw calls, bindings). Log on creation and
  on error only.

---

## 9. What the RHI guarantees (to consumers)

- **Ownership**: everything returned as `unique_ptr` is yours. Everything
  returned as a raw pointer is non-owning and valid for the lifetime of its
  owner.
- **Thread safety**: RHI is **not** thread-safe unless stated.
  `DescriptorLayoutCache` is not thread-safe. Resource creation should happen
  on the main thread (or a designated render thread).
- **Format support**: `Format` enum values map to the closest backend format.
  Some backends may not support all formats; check at runtime if you rely on
  exotic ones.
- **`DescriptorWriteList` empty**: `CreateDescriptorSet` with an empty write
  list must fail (log error, return `nullptr`).
- **Null checks**: passing a null `IDescriptorSetLayout*`, `IDescriptorPool*`,
  `IBuffer*`, `ITextureView*`, or `ISampler*` (where required) must log an
  error and return `nullptr`.

---

## 10. What the RHI does NOT guarantee (yet)

- **Bindless / descriptor indexing**: not implemented. Array bindings
  (`descriptorCount > 1`) are not supported in a single `DescriptorWrite`.
- **MRT**: `RenderTargetDesc` is single-color. Multi-render-target is a TODO.
- **Async compute / transfer queues**: single graphics queue + present queue.
- **Timeline semaphores**: not exposed.
- **Push constants**: limited to `kMaxPushSize` (128 bytes), which is the
  cross-API minimum.
- **Mipmap generation**: not automatic. `CreateTexture` with `mipLevels > 1`
  does not generate mips — only the top level is initialized. Mip generation
  is a separate helper (TBD).
- **Render graph**: not implemented. Render passes are explicitly sequenced by
  the caller.

---

## 11. Checklist for a new backend

Before claiming "backend X is done", make sure:

- [ ] `IDevice` implements all factories (return `unique_ptr`).
- [ ] `IBuffer::Update` works for host-visible buffers; logs an error otherwise.
- [ ] `BufferDesc::size` / `initialDataSize` convention is respected.
- [ ] `CreateDescriptorSet` handles all `DescriptorType` values with proper
      field validation.
- [ ] Descriptor update intermediate data (buffer info, image info, writes)
      stays alive until the descriptor set is fully updated.
- [ ] `NK_COMBINED_IMAGE_SAMPLER` is either natively supported or split into
      image + sampler (D3D11 / D3D12).
- [ ] Swapchain texture wrappers skip destroying the underlying GPU resource
      (owned by the swapchain).
- [ ] `BeginRendering` / `EndRendering` handle attachment state transitions.
- [ ] `WaitIdle` waits for all GPU work.
- [ ] Every log category is defined with `DEFINE_LOG_CATEGORY`.
- [ ] Null-handle checks are in place (creation failure → log + return).
- [ ] A smoke test runs: clear a render target to red, read back the pixel,
      assert it's red.

For API-specific implementation notes (Vulkan layout transitions, D3D12
descriptor heaps, etc.), see `backends/<api>_notes.md`.

---

## 12. Known issues / open questions (RHI-wide)

- `LogBuffer::Init()` must be called from `main()` before any signal handler
  can fire (see `Logs/log.h`).
- `DescriptorBinding::operator==` is fixed (`&&` instead of `||`), but the
  hash function still hashes fields in a specific order — changing the struct
  layout requires revisiting the hash.

For Vulkan-specific issues, see `backends/vulkan_notes.md`.