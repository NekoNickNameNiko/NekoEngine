#pragma once

#include <RHI/Include/i_type.h>
#include <Logs/log_macro.h>
#include <type_traits>

// Resource
#include <Resources/mesh.h>
#include <Resources/material.h>
#include <Resources/material_instance.h>

DECLARE_LOG_CATEGORY_EXTERN(LogResourceManager)

template <typename T> struct ResourceHandle
{
        uint32_t index      = UINT32_MAX;
        uint32_t generation = 0;

        bool IsValid() const
        {
            return index != UINT32_MAX;
        }
};

template <typename T> struct ResourceSlot
{
        std::unique_ptr<T> resource;
        uint32_t           generation = 1;
        bool               occupied   = false;
};

class Mesh;
class Material;
class Texture;

class ResourceManager
{
        class Renderer& m_Renderer;

        std::vector<ResourceSlot<Mesh>>     m_Meshes;
        std::vector<ResourceSlot<Material>> m_Materials;
        std::vector<ResourceSlot<Texture>>  m_Textures;
        // std::vector<ResourceSlot<Sampler>>  m_Samplers;

        template <typename T> std::vector<ResourceSlot<T>>* GetResourceSlots();

        template <typename T> ResourceSlot<T>* GetUnoccupiedSlot();

    public:

        explicit ResourceManager(Renderer& _renderer);

        ResourceHandle<Mesh>     LoadMesh(const std::string& _path);     // .obj => Mesh
        ResourceHandle<Material> LoadMaterial(const std::string& _path); // .mtl => Material
        ResourceHandle<Texture>  LoadTexture(const std::string& _path);  // .png => Texture
        // ResourceHandle<Sampler>  GetOrCreateSampler(const RHI::SamplerDesc& _desc); // cache per desc

        bool UnloadMesh(const ResourceHandle<Mesh>& _handle);

        Mesh* GetMesh(const ResourceHandle<Mesh>& _handle);

        template <typename T> T* GetResource(const ResourceHandle<T>& _handle);

        template <typename T> bool UnloadResource(const ResourceHandle<T>& _handle);

        void UnloadAll();
};

template <typename T> inline std::vector<ResourceSlot<T>>* ResourceManager::GetResourceSlots()
{
    if constexpr (std::is_same_v<T, Mesh>)
        return &m_Meshes;
    else if constexpr (std::is_same_v<T, Material>)
        return &m_Materials;
    else if constexpr (std::is_same_v<T, Texture>)
        return &m_Textures;
    else
        return nullptr;
}

template <typename T> inline ResourceSlot<T>* ResourceManager::GetUnoccupiedSlot()
{
    std::vector<ResourceSlot<T>>* slots = GetResourceSlots<T>();
    if (!slots)
        return nullptr;
    for (ResourceSlot<T>& slot : *slots)
    {
        if (!slot.occupied)
            return &slot;
    }
    // No unoccupied slot found, create a new one
    slots->emplace_back();
    return &slots->back();
}

template <typename T> inline T* ResourceManager::GetResource(const ResourceHandle<T>& _handle)
{
    std::vector<ResourceSlot<T>>* slots = GetResourceSlots<T>();
    if (!slots || _handle.index >= slots->size())
        return nullptr;
    ResourceSlot<T>& slot = (*slots)[_handle.index];
    if (!slot.occupied || slot.generation != _handle.generation)
        return nullptr;
    return slot.resource.get();
}

template <typename T> inline bool ResourceManager::UnloadResource(const ResourceHandle<T>& _handle)
{
    std::vector<ResourceSlot<T>>* slots = GetResourceSlots<T>();
    if (!slots || _handle.index >= slots->size())
        return false;
    ResourceSlot<T>& slot = (*slots)[_handle.index];
    if (!slot.occupied || slot.generation != _handle.generation)
        return false;
    slot.resource.reset();
    slot.occupied = false;
    slot.generation++; // Increment generation to invalidate handles

    return true;
}
