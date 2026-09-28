#pragma once

#include <vector>
#include <cstdint>
#include <glm/glm.hpp>

enum class MeshType
{
    Cube,
    FlatPlane
};

struct Vertex
{
    glm::vec4 color{1.0f};
    glm::vec3 position{0.0f};
    glm::vec3 normals{0.0f, 1.0f, 0.0f};
    glm::vec3 size{1.0f};
    glm::vec2 tex_coords{0.0f};
    glm::vec3 rotation{0.0f};
};

struct Mesh
{
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
};

class Object
{
public:
    // Single constructor handling both Cube and FlatPlane generation
    Object(MeshType type, int resolution = 2, float size = 1.0f, glm::vec2 position = glm::vec2(0.0f), glm::vec4 color = glm::vec4(1.0f))
        : position(position), size(size), rotation(0.0f)
    {
        if (type == MeshType::Cube)
        {
            float h = size * 0.5f;

            struct FaceDef {
                glm::vec3 normal;
                glm::vec3 corners[4]; // BL, BR, TR, TL
            };

            FaceDef faces[6] = {
                // Front (+Z)
                { { 0.0f,  0.0f,  1.0f}, { {-h, -h,  h}, { h, -h,  h}, { h,  h,  h}, {-h,  h,  h} } },
                // Back (-Z)
                { { 0.0f,  0.0f, -1.0f}, { { h, -h, -h}, {-h, -h, -h}, {-h,  h, -h}, { h,  h, -h} } },
                // Left (-X)
                { {-1.0f,  0.0f,  0.0f}, { {-h, -h, -h}, {-h, -h,  h}, {-h,  h,  h}, {-h,  h, -h} } },
                // Right (+X)
                { { 1.0f,  0.0f,  0.0f}, { { h, -h,  h}, { h, -h, -h}, { h,  h, -h}, { h,  h,  h} } },
                // Top (+Y)
                { { 0.0f,  1.0f,  0.0f}, { {-h,  h,  h}, { h,  h,  h}, { h,  h, -h}, {-h,  h, -h} } },
                // Bottom (-Y)
                { { 0.0f, -1.0f,  0.0f}, { {-h, -h, -h}, { h, -h, -h}, { h, -h,  h}, {-h, -h,  h} } }
            };

            glm::vec2 uvs[4] = {
                {0.0f, 0.0f},
                {1.0f, 0.0f},
                {1.0f, 1.0f},
                {0.0f, 1.0f}
            };

            mesh.vertices.reserve(24);
            mesh.indices.reserve(36);

            for (int f = 0; f < 6; ++f)
            {
                uint32_t base_idx = static_cast<uint32_t>(mesh.vertices.size());

                for (int v = 0; v < 4; ++v)
                {
                    Vertex vert{};
                    vert.position   = faces[f].corners[v] + glm::vec3(position.x, 0.0f, position.y);
                    vert.normals    = faces[f].normal;
                    vert.color      = color;
                    vert.tex_coords = uvs[v];
                    vert.size       = glm::vec3(size);
                    vert.rotation   = glm::vec3(0.0f);

                    mesh.vertices.push_back(vert);
                }

                // 2 Triangles per face (CCW winding)
                mesh.indices.push_back(base_idx + 0);
                mesh.indices.push_back(base_idx + 1);
                mesh.indices.push_back(base_idx + 2);

                mesh.indices.push_back(base_idx + 2);
                mesh.indices.push_back(base_idx + 3);
                mesh.indices.push_back(base_idx + 0);
            }
        }
        else if (type == MeshType::FlatPlane)
        {
            if (resolution < 2) resolution = 2;

            int total_vertices = resolution * resolution;
            int total_quads    = (resolution - 1) * (resolution - 1);

            mesh.vertices.reserve(total_vertices);
            mesh.indices.reserve(total_quads * 6);

            float half_size = size * 0.5f;
            float step = size / static_cast<float>(resolution - 1);

            // 1. Grid Vertices on X-Z plane
            for (int z = 0; z < resolution; ++z)
            {
                float z_pos = -half_size + (z * step) + position.y;
                float v_tex = static_cast<float>(z) / static_cast<float>(resolution - 1);

                for (int x = 0; x < resolution; ++x)
                {
                    float x_pos = -half_size + (x * step) + position.x;
                    float u_tex = static_cast<float>(x) / static_cast<float>(resolution - 1);

                    Vertex vert{};
                    vert.position   = glm::vec3(x_pos, 0.0f, z_pos);
                    vert.normals    = glm::vec3(0.0f, 1.0f, 0.0f);
                    vert.color      = color;
                    vert.tex_coords = glm::vec2(u_tex, v_tex);
                    vert.size       = glm::vec3(1.0f);
                    vert.rotation   = glm::vec3(0.0f);

                    mesh.vertices.push_back(vert);
                }
            }

            // 2. Grid Triangles
            for (int z = 0; z < resolution - 1; ++z)
            {
                for (int x = 0; x < resolution - 1; ++x)
                {
                    uint32_t top_left     = static_cast<uint32_t>(z * resolution + x);
                    uint32_t top_right    = top_left + 1;
                    uint32_t bottom_left  = static_cast<uint32_t>((z + 1) * resolution + x);
                    uint32_t bottom_right = bottom_left + 1;

                    mesh.indices.push_back(top_left);
                    mesh.indices.push_back(bottom_left);
                    mesh.indices.push_back(top_right);

                    mesh.indices.push_back(top_right);
                    mesh.indices.push_back(bottom_left);
                    mesh.indices.push_back(bottom_right);
                }
            }
        }
    }

    Mesh& get_mesh() { return mesh; }
    const Mesh& get_mesh() const { return mesh; }

    void set_rotation(glm::vec3 rot) { rotation = rot; }
    glm::vec3& get_rotation() { return rotation; }
    const glm::vec3& get_rotation() const { return rotation; }

private:
    Mesh mesh;
    glm::vec2 position{0.0f};
    glm::vec3 rotation{0.0f};
    float size{1.0f};
};
