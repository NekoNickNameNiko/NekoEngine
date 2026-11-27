#pragma once

class Mesh;
class MaterialInstance;

class MeshRenderer
{
    public:

        MeshRenderer() = default;
        ~MeshRenderer() = default;

        void SetMesh(Mesh* mesh) { m_Mesh = mesh; }

        Mesh* GetMesh() const { return m_Mesh; }

        void SetMaterialInstance(MaterialInstance* material) { m_Material = material; }

        MaterialInstance* GetMaterial() const { return m_Material; }

    private:

        Mesh* m_Mesh = nullptr;
        MaterialInstance* m_Material = nullptr;
};
