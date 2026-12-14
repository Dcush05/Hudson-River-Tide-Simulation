#pragma once

#include "glm/ext/vector_float2.hpp"
#include "../utils.h"
#include <cstdio>
#include <vector>
#include <cstdint>
#include <glm/glm.hpp>
#include <limits>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <glad/glad.h>


struct Vertex
{
    glm::vec4 color{1.0f};
    glm::vec3 position{0.0f};
    glm::vec3 normals{0.0f, 1.0f, 0.0f};
    glm::vec3 size{1.0f};
    glm::vec3 rotation{0.0f};
    glm::vec2 tex_coords{0.0f};
	u32 flags;
	float radius;
};
struct Vertex_Container
{
	Vertex* data;
	u64 count;
	u64 capacity;
};


inline void vertex_container_init(Arena* arena, Vertex_Container* container, u64 capacity)
{
	container->capacity = capacity;
	container->count = 0;
	container->data = (Vertex*)arena_push(arena, capacity * sizeof(Vertex));
}

inline void vertex_container_push(Vertex_Container* container, Vertex* v)
{
	if(!container)
		return;


	ASSERT(container->data, "Container data is not properly allocated");
	ASSERT(container->count < container->capacity, "Container has reached capacity");

	container->data[container->count] = *v;
	container->count++;
	/*fprintf(stderr, "data=%p mod16=%zu count=%llu cap=%llu sizeof(Vertex)=%zu alignof=%zu\n",
        (void*)container->data,
        (size_t)container->data % 16,
        (unsigned long long)container->count,
        (unsigned long long)container->capacity,
        sizeof(Vertex), alignof(Vertex));*/
}


enum Texture_Type
{
	TEXTURE_NIL,
	TEXTURE_2D,
};



struct Texture
{
	String8 path;
	GLuint texture_id;
	Texture_Type type;
	u32 width, height, channel_count;

};


Texture texture_init(const char* path, Texture_Type type);
void generate(Texture* texture);

struct Mesh
{
    Vertex_Container vertices;
    std::vector<uint32_t> indices;
	glm::vec3 min_position;
	glm::vec3 max_position;
	GLuint vao;
	GLuint vbo;
	u64 vertex_count;
	u64 indice_count;
    u64 triangle_count;

};

enum Object_Type
{
	OBJECT_NIL,
	OBJECT_TERRAIN_MODEL_3D,
	OBJECT_TERRAIN_MODEL_2D
};


struct Object
{
	Mesh mesh;
	Texture texture;
	glm::mat4 model;
	glm::vec3 position;
	glm::vec3 size;
	glm::vec3 rotation;
	Vec3f middle_point;
	float max_water_height;
	Object_Type type;
};



Object object_init(Object_Type type);

void object_generate_from_file(Arena* arena, Object* obj, const char* filepath, Vec2f pos, Vec4f texture_rect, Vec2f scale);
void object_generate_water_limits(Object* obj);
void quad2d_build_water(Arena* arena, Vertex_Container* out_verts, float x0, float x1, float y_floor, float y_ceiling);
void object_set_position(Object* obj, glm::vec3 position);
void object_set_rotation_x(Object* obj, f32 x);
void object_set_rotation_y(Object* obj, f32 x);
void object_set_rotation_z(Object* obj, f32 x);

/*class Object
{
public:
    // Single constructor handling both Cube and FlatPlane generation
    Object(MeshType type, int resolution = 2, float size = 1.0f, glm::vec2 position = glm::vec2(0.0f), glm::vec4 color = glm::vec4(1.0f))
        : position(position), size(size), rotation(0.0f)
    {
        std::string filepath = "terrain_data.bin";
		std::ifstream file(filepath, std::ios::binary);
		if (!file.is_open()) {
			std::cerr << "Failed to open bin file: " << filepath << std::endl;
			return;
		}
	

		
		file.read(reinterpret_cast<char*>(&mesh.vertex_count), sizeof(unsigned int));
		file.read(reinterpret_cast<char*>(&mesh.indice_count), sizeof(unsigned int));

		printf("Mesh count is %d\n", mesh.vertex_count);
		mesh.vertex_count = 6084;
		mesh.indice_count = 35574;

		mesh.vertices.resize(mesh.vertex_count);
		mesh.indices.resize(mesh.indice_count);

		file.read(reinterpret_cast<char*>(mesh.vertices.data()), mesh.vertex_count * sizeof(Vertex));
		file.read(reinterpret_cast<char*>(mesh.indices.data()),	mesh.indice_count * sizeof(unsigned int));

		file.close();

    }
	glm::vec3 get_center() const
    {
        if (mesh.vertices.empty()) return glm::vec3(0.0f);

        glm::vec3 min_bound(std::numeric_limits<float>::max());
        glm::vec3 max_bound(std::numeric_limits<float>::lowest());

        for (const auto& vert : mesh.vertices)
        {
            min_bound = glm::min(min_bound, vert.position);
            max_bound = glm::max(max_bound, vert.position);
        }

        return (min_bound + max_bound) * 0.5f;
    }
	glm::vec3 get_extents() const
    {
        if (mesh.vertices.empty()) return glm::vec3(0.0f);

        glm::vec3 min_bound(std::numeric_limits<float>::max());
        glm::vec3 max_bound(std::numeric_limits<float>::lowest());

        for (const auto& vert : mesh.vertices)
        {
            min_bound = glm::min(min_bound, vert.position);
            max_bound = glm::max(max_bound, vert.position);
        }

        return (max_bound - min_bound) * 0.5f;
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
};*/
