#include <Managers/resource_manager.h>
#include <Resources/mesh.h>
#include <Resources/material.h>
#include <Resources/texture.h>
#include <Renderer/renderer.h>
#include <Logs/log.h>

DEFINE_LOG_CATEGORY(LogResourceManager)

ResourceManager::ResourceManager(Renderer& _renderer) : m_Renderer(_renderer)
{
}

ResourceHandle<Mesh> ResourceManager::LoadMesh(const std::string& _path)
{
    LOG(logTemp, LogResourceManager, "Create Mesh...");
    ResourceHandle<Mesh> handle = ResourceHandle<Mesh>();
    ResourceSlot<Mesh>*  slot   = GetUnoccupiedSlot<Mesh>();

    // TODO : load mesh from file
    const std::vector<RHI::Vertex> vertex = {
        { { -0.5f, -0.5f }, { 1.0f, 0.0f, 0.0f } },
        { { 0.5f, -0.5f },  { 0.0f, 1.0f, 0.0f } },
        { { 0.5f, 0.5f },   { 0.0f, 0.0f, 1.0f } },
        { { -0.5f, 0.5f },  { 1.0f, 1.0f, 1.0f } }
    };

    const std::vector<uint16_t> index = { 0, 1, 2, 2, 3, 0 };
    // if mesh load failed, return invalid handle

    std::unique_ptr<Mesh> mesh = m_Renderer.CreateMesh(vertex, index);

    slot->occupied = true;
    slot->resource = std::move(mesh);

    handle.index      = static_cast<uint32_t>(slot - m_Meshes.data());
    handle.generation = slot->generation;
    return handle;
}

ResourceHandle<Material> ResourceManager::LoadMaterial(const std::string& _path)
{
    ResourceHandle<Material> handle = ResourceHandle<Material>();
    return handle;
}

ResourceHandle<Texture> ResourceManager::LoadTexture(const std::string& _path)
{
    ResourceHandle<Texture> handle = ResourceHandle<Texture>();
    return handle;
}

bool ResourceManager::UnloadMesh(const ResourceHandle<Mesh>& _handle)
{
    ResourceSlot<Mesh>& slot = m_Meshes[_handle.index];
    if (!slot.occupied || slot.generation != _handle.generation)
        return false;

    slot.resource.reset();
    slot.generation++;
    slot.occupied = false;

    return true;
}

Mesh* ResourceManager::GetMesh(const ResourceHandle<Mesh>& _handle)
{
    ResourceSlot<Mesh>& slot = m_Meshes[_handle.index];
    if (!slot.occupied || slot.generation != _handle.generation)
        return nullptr;
    return slot.resource.get();
}

void ResourceManager::UnloadAll()
{
    for (auto& slot : m_Meshes)
    {
        if (slot.occupied)
        {
            slot.resource.reset();
            slot.occupied = false;
            slot.generation++; // Increment generation to invalidate handles
        }
    }
    for (auto& slot : m_Materials)
    {
        if (slot.occupied)
        {
            slot.resource.reset();
            slot.occupied = false;
            slot.generation++; // Increment generation to invalidate handles
        }
    }
    for (auto& slot : m_Textures)
    {
        if (slot.occupied)
        {
            slot.resource.reset();
            slot.occupied = false;
            slot.generation++; // Increment generation to invalidate handles
        }
    }
}
