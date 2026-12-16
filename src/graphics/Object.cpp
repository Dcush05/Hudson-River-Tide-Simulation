#include "Object.hpp"
#include "glm/ext/vector_float4.hpp"
#include <cfloat>
#include <cstdio>

#define TINYOBJ_LOADER_C_IMPLEMENTATION
#include "tinyobj_loader_c.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#ifdef WEB_PLATFORM_ENABLED
#endif

#include <sys/stat.h>
#define NOT_WATER_FLAG 0

#define IS_WATER_FLAG 1
inline void calc_norms(float N[3], float v0[3], float v1[3], float v2[3])
{
	  float v10[3];
	  float v20[3];
	  float len2;

	  v10[0] = v1[0] - v0[0];
	  v10[1] = v1[1] - v0[1];
	  v10[2] = v1[2] - v0[2];

	  v20[0] = v2[0] - v0[0];
	  v20[1] = v2[1] - v0[1];
	  v20[2] = v2[2] - v0[2];

	  N[0] = v20[1] * v10[2] - v20[2] * v10[1];
	  N[1] = v20[2] * v10[0] - v20[0] * v10[2];
	  N[2] = v20[0] * v10[1] - v20[1] * v10[0];

	  len2 = N[0] * N[0] + N[1] * N[1] + N[2] * N[2];
	  if (len2 > 0.0f) {
		float len = (float)sqrt((double)len2);

		N[0] /= len;
		N[1] /= len;
		N[2] /= len; 

		
	}
}

static void my_file_reader(
    void* ctx,
    const char* filename,
    int is_mtl,
    const char* obj_filename,
    char** out_buf,
    size_t* out_len)
{
  //  printf("Attempting to read: %s (is_mtl: %d)\n", filename, is_mtl);
    
    FILE* file = fopen(filename, "rb");
	
	if (!file) {
        fprintf(stderr, "Failed to open %s: %s\n", filename, strerror(errno));
        *out_buf = NULL;
        *out_len = 0;
        return;
    }
    
 //   printf("File opened successfully\n");
    
    fseek(file, 0, SEEK_END);
    long len = ftell(file);
//    printf("File size: %ld bytes\n", len);
    
    if (len <= 0) {
        fprintf(stderr, "File is empty or ftell failed\n");
        fclose(file);
        *out_buf = NULL;
        *out_len = 0;
        return;
    }
    
    fseek(file, 0, SEEK_SET);
    
    /*char* data = (char*)malloc(len + 1);
    if (!data) {
        fclose(file);
        fprintf(stderr, "Failed to allocate buffer for %ld bytes\n", len);
        *out_buf = NULL;
        *out_len = 0;
        return;
    }
    
    size_t bytes_read = fread(data, 1, len, file);
    printf("Bytes read: %zu of %ld\n", bytes_read, len);
    
    if (bytes_read != (size_t)len) {
        fprintf(stderr, "Failed to read complete file. Expected %ld, got %zu\n", len, bytes_read);
        free(data);
        fclose(file);
        *out_buf = NULL;
        *out_len = 0;
        return;
    }
    
    data[len] = '\0';*/
	char* data = (char*)arena_push((Arena*)ctx, len+1);
	if (!data) {
        fclose(file);
        fprintf(stderr, "Failed to allocate buffer for %ld bytes\n", len);
        *out_buf = NULL;
        *out_len = 0;
        return;
    }
    
    size_t bytes_read = fread(data, 1, len, file);
   // printf("Bytes read: %zu of %ld\n", bytes_read, len);
    
    if (bytes_read != (size_t)len) {
        fprintf(stderr, "Failed to read complete file. Expected %ld, got %zu\n", len, bytes_read);
        free(data);
        fclose(file);
        *out_buf = NULL;
        *out_len = 0;
        return;
    }
    
    data[len] = '\0';
	

	
    fclose(file);
    
    // Debug: print first few lines of the file
   /* printf("First 200 characters of file:\n");
    for (int i = 0; i < len && i < 200; i++) {
        if (data[i] == '\n') {
            printf("\\n");
        } else if (data[i] == '\r') {
            printf("\\r");
        } else if (data[i] >= 32 && data[i] <= 126) {
            printf("%c", data[i]);
        } else {
            printf("[%02x]", (unsigned char)data[i]);
        }
    }*/
   /// printf("\n");
    
    *out_buf = data;
    *out_len = (size_t)len;
    
  //  printf("Successfully read %zu bytes from %s\n", (size_t)len, filename);

}
Object object_init(Object_Type type)
{
	Object obj = (Object){};
	
	obj.mesh.max_position[0] = -FLT_MAX;
	obj.mesh.max_position[1] = -FLT_MAX;
	obj.mesh.max_position[2] = -FLT_MAX;


	obj.mesh.min_position[0] = FLT_MAX;
	obj.mesh.min_position[1] = FLT_MAX;
	obj.mesh.min_position[2] = FLT_MAX;
	obj.type = type;


	return obj;
}
void object_generate_from_file(Arena* arena, Object* obj, const char* filepath, Vec2f pos, Vec4f texture_rect, Vec2f scale)
{
	if(obj->type == OBJECT_TERRAIN_MODEL_3D)
	{


		tinyobj_attrib_t attrib{};
		tinyobj_shape_t* shapes;
		tinyobj_material_t* materials;
		size_t shape_count = 0;
		size_t material_count = 0;

		s32 check = tinyobj_parse_obj(&attrib, &shapes, &shape_count, &materials, &material_count, filepath, my_file_reader, arena, TINYOBJ_FLAG_TRIANGULATE);
		ASSERT(check == TINYOBJ_SUCCESS, "Unable to load model at path: %s", filepath)

		obj->mesh.triangle_count = attrib.num_face_num_verts;	
		vertex_container_init(arena, &obj->mesh.vertices, (obj->mesh.triangle_count * 3) * 50);

		s64 face_offset = 0;
		float bmin[3], bmax[3];

		bmin[0] = FLT_MAX;
		bmin[1] = FLT_MAX;
		bmin[2] = FLT_MAX;
		bmax[0] = -FLT_MAX;
		bmax[1] = -FLT_MAX;
		bmax[2] = -FLT_MAX;

		
	//	fprintf(stderr, "Generating model vertices from %s...\n", filepath);
		for(s64 idx = 0; idx < obj->mesh.triangle_count; ++idx)
		{
			for(s64 j = 0; j < attrib.face_num_verts[idx] / 3; ++j)
			{
				float v[3][3];
				float n[3][3];
				float c[3];

				float len2 = 0;
				tinyobj_vertex_index_t idx0 = attrib.faces[face_offset + 3 * j + 0];
				tinyobj_vertex_index_t idx1 = attrib.faces[face_offset + 3 * j + 1];
				tinyobj_vertex_index_t idx2 = attrib.faces[face_offset + 3 * j + 2];

				for(s64 k = 0; k < 3; ++k)
				{
					s32 f0 = idx0.v_idx;
					s32 f1 = idx1.v_idx;
					s32 f2 = idx2.v_idx;
					
					assert(f0 >= 0);
					assert(f1 >= 0);
					assert(f2 >= 0);
					v[0][k] = attrib.vertices[3 * (size_t)f0 + k];
					v[1][k] = attrib.vertices[3 * (size_t)f1 + k];
					v[2][k] = attrib.vertices[3 * (size_t)f2 + k];
					bmin[k] = (v[0][k] < bmin[k]) ? v[0][k] : bmin[k];
					bmin[k] = (v[1][k] < bmin[k]) ? v[1][k] : bmin[k];
					bmin[k] = (v[2][k] < bmin[k]) ? v[2][k] : bmin[k];
					bmax[k] = (v[0][k] > bmax[k]) ? v[0][k] : bmax[k];
					bmax[k] = (v[1][k] > bmax[k]) ? v[1][k] : bmax[k];
					bmax[k] = (v[2][k] > bmax[k]) ? v[2][k] : bmax[k];
				}
				if(attrib.num_normals > 0)
				{
					s32 f0 = idx0.vn_idx;
					s32 f1 = idx1.vn_idx;
					s32 f2 = idx2.vn_idx;
					if (f0 >= 0 && f1 >= 0 && f2 >= 0) {
						assert(f0 < (s32)attrib.num_normals);
						assert(f1 < (s32)attrib.num_normals);
						assert(f2 < (s32)attrib.num_normals);
					for (size_t k = 0; k < 3; k++) {
					  n[0][k] = attrib.normals[3 * (size_t)f0 + k];
					  n[1][k] = attrib.normals[3 * (size_t)f1 + k];
					  n[2][k] = attrib.normals[3 * (size_t)f2 + k];
					}
				} else { 
					calc_norms(n[0], v[0], v[1], v[2]);
					n[1][0] = n[0][0];
					n[1][1] = n[0][1];
					n[1][2] = n[0][2];
					n[2][0] = n[0][0];
					n[2][1] = n[0][1];
					n[2][2] = n[0][2];
				}
				} else {
					  calc_norms(n[0], v[0], v[1], v[2]);
					  n[1][0] = n[0][0];
					  n[1][1] = n[0][1];
					  n[1][2] = n[0][2];
					  n[2][0] = n[0][0];
					  n[2][1] = n[0][1];
					  n[2][2] = n[0][2];
				}
				Vertex vert;
				s64 vert_indices[3] = {idx0.vt_idx, idx1.vt_idx, idx2.vt_idx};
				for (size_t k = 0; k < 3; k++) {
						
					vert.position[0] = v[k][0];
					vert.position[1] = v[k][1];
					vert.position[2] = v[k][2];

					vert.normals[0] = n[k][0];
					vert.normals[1] = n[k][1];
					vert.normals[2] = n[k][2];

					  int tex_idx = vert_indices[k];
					  if(tex_idx >= 0)
					  {
						vert.tex_coords[0] = attrib.texcoords[2 * (size_t)tex_idx + 0];
						vert.tex_coords[1] = 1.0 - attrib.texcoords[2 * (size_t)tex_idx + 1];
						}else{

							vert.tex_coords[0] = 0.0f;
							vert.tex_coords[1] = 0.0f;
						}

					  c[0] = n[k][0];
					  c[1] = n[k][1];
					  c[2] = n[k][2];
					  vert.color[0] = c[0];
					  vert.color[1] = c[1];
					  vert.color[2] = c[2];
					  len2 = c[0] * c[0] + c[1] * c[1] + c[2] * c[2];
					  if (len2 > 0.0f) {
						float len = (float)sqrt((double)len2);

						c[0] /= len;
						c[1] /= len;
						c[2] /= len;
					  }

					  vert.color[0] = c[0] * 0.5f + 0.5f;
					  vert.color[1] = c[1] * 0.5f + 0.5f;
					  vert.color[2] = c[2] * 0.5f + 0.5f;

				  if (attrib.material_ids[idx] >= 0) {
					s32 matidx = attrib.material_ids[idx];
					vert.color[0]= materials[matidx].diffuse[0];
					vert.color[1]= materials[matidx].diffuse[1];
					vert.color[2]= materials[matidx].diffuse[2];
					
				  } 
				  const float blue_margin = 0.15f;
				  bool is_blue = (vert.color[2] > vert.color[0] + blue_margin) &&
								 (vert.color[2] > vert.color[1] + blue_margin);

				  vert.flags = is_blue ? IS_WATER_FLAG : NOT_WATER_FLAG;


				  vertex_container_push(&obj->mesh.vertices, &vert);
				}

			}
				face_offset += attrib.face_num_verts[idx];
		}
	//	printf("Vertex count: %llu\n", obj->mesh.vertex_count);
	//	fprintf(stderr, "Completed vertice generation :)\n");	
		tinyobj_attrib_free(&attrib);
		tinyobj_materials_free(materials, material_count);
		tinyobj_shapes_free(shapes, shape_count);

	}else if(obj->type == OBJECT_TERRAIN_MODEL_2D)
	{
		obj->texture = texture_init(filepath, TEXTURE_2D);

		float tex_w = (float)obj->texture.width;
		float tex_h = (float)obj->texture.height;

		// Interpret `rect` as {x, y, w, h} in texture pixel coordinates.
		// If `rect.z` or `rect.w` is <= 0, fall back to the full texture.
		float rx = texture_rect.x;
		float ry = texture_rect.y;
		float rw = texture_rect.w;
		float rh = texture_rect.h;

		float quad_w = rw * scale.x;
		float quad_h = rh * scale.y;
		float x0 = pos.x;
		float y0 = pos.y;
		float x1 = x0 + quad_w;
		float y1 = y0 + quad_h;

		// Direct top-down UVs (when texture_init already flips rows on load)
		float u0 = rx / tex_w;
		float u1 = (rx + rw) / tex_w;
		float v0 = ry / tex_h;
		float v1 = (ry + rh) / tex_h;

		obj->mesh.triangle_count = 2;
		vertex_container_init(arena, &obj->mesh.vertices, 6);

		float quad_pos[6][2] = {
			{x0, y0}, {x1, y0}, {x1, y1},
			{x0, y0}, {x1, y1}, {x0, y1},
		};
		float quad_uv[6][2] = {
			{u0, v0}, {u1, v0}, {u1, v1},
			{u0, v0}, {u1, v1}, {u0, v1},
		};
	
		for (int i = 0; i < 6; ++i)
		{
			Vertex vert{};
			vert.position[0] = quad_pos[i][0];
			vert.position[1] = quad_pos[i][1];
			vert.position[2] = 0.0f;

			vert.normals[0] = 0.0f;
			vert.normals[1] = 0.0f;
			vert.normals[2] = 1.0f;

			vert.tex_coords[0] = quad_uv[i][0];
			vert.tex_coords[1] = quad_uv[i][1];

			vert.color[0] = 1.0f;
			vert.color[1] = 1.0f;
			vert.color[2] = 1.0f;

			vert.flags = NOT_WATER_FLAG;
			vertex_container_push(&obj->mesh.vertices, &vert);
		}
	}
}
//TODO: Make thsi code compatible with 2d
void object_generate_water_limits(Object* obj)
{
    float mn[3] = { FLT_MAX,  FLT_MAX,  FLT_MAX };
    float mx[3] = { -FLT_MAX, -FLT_MAX, -FLT_MAX };

    const float grass_r = 0.201555f;
    const float grass_g = 0.665388f;
    const float grass_b = 0.090842f;
    const float color_tol = 0.01f;

    bool found_grass = false;
    float grass_max_y = -FLT_MAX;

    for (u64 idx = 0; idx < obj->mesh.vertices.count; idx++)
    {
        Vertex* v = &obj->mesh.vertices.data[idx];
        if (v->flags) continue;

        for (int k = 0; k < 3; ++k)
        {
            mn[k] = fminf(mn[k], v->position[k]);
            mx[k] = fmaxf(mx[k], v->position[k]);
        }

        if (fabsf(v->color[0] - grass_r) <= color_tol &&
            fabsf(v->color[1] - grass_g) <= color_tol &&
            fabsf(v->color[2] - grass_b) <= color_tol)
        {
            found_grass = true;
            grass_max_y = fmaxf(grass_max_y, v->position[1]);
        }
    }

		printf("found_grass=%d grass_max_y=%.3f mx_y=%.3f\n",
           found_grass ? 1 : 0, grass_max_y, mx[1]);

    if (mn[0] == FLT_MAX) return;

    obj->middle_point.x = mn[0] + (mx[0] - mn[0]) * 0.5f;
    obj->middle_point.y = mn[1] + (mx[1] - mn[1]) * 0.5f;
    obj->middle_point.z = mn[2] + (mx[2] - mn[2]) * 0.5f;


	obj->max_water_height = grass_max_y;


    /*float min_expected_tide = -1.0f;
    float max_expected_tide =  5.0f;
    float normalized_tide = (min_expected_tide) / (max_expected_tide - min_expected_tide);
    normalized_tide = std::clamp(normalized_tide, 0.0f, 1.0f);*/

   // const float bottom_y = mn[1];
    //const float max_water_y = found_grass ? grass_max_y : mx[1];
    //const float top_y = bottom_y + (max_water_y - bottom_y) * normalized_tide;

}


    
#define WATER_SEGMENTS 128

void quad2d_build_water(Arena* arena, Vertex_Container* out_verts,
                        float x0, float x1, float y_floor, float y_ceiling)
{
    vertex_container_init(arena, out_verts, WATER_SEGMENTS * 6);

    for (int s = 0; s < WATER_SEGMENTS; ++s)
    {
        float u0 = (float)s       / WATER_SEGMENTS;
        float u1 = (float)(s + 1) / WATER_SEGMENTS;
        float xa = x0 + (x1 - x0) * u0;
        float xb = x0 + (x1 - x0) * u1;

        float pos[6][2] = {
            {xa, y_ceiling}, {xb, y_ceiling}, {xb, y_floor},
            {xa, y_ceiling}, {xb, y_floor},   {xa, y_floor},
        };
        float uv[6][2] = {
            {u0, 0}, {u1, 0}, {u1, 1},
            {u0, 0}, {u1, 1}, {u0, 1},
        };

        for (int i = 0; i < 6; ++i)
        {
            Vertex vert{};
            vert.position[0] = pos[i][0];
            vert.position[1] = pos[i][1];
            vert.position[2] = 0.01f;
            vert.normals[2]  = 1.0f;
            vert.tex_coords[0] = uv[i][0];
            vert.tex_coords[1] = uv[i][1];   // y == 0 -> surface vertex
            vert.color[0] = 0.12f; vert.color[1] = 0.48f;
            vert.color[2] = 0.82f; vert.color[3] = 0.85f;
            vert.flags = IS_WATER_FLAG;
            vertex_container_push(out_verts, &vert);
        }
    }
}
/*void object_generate_water(Object* obj, float water_level_ratio, uint32_t grid_res_x, uint32_t grid_res_z)
{
    float mn[3] = { FLT_MAX,  FLT_MAX,  FLT_MAX};
    float mx[3] = {-FLT_MAX, -FLT_MAX, -FLT_MAX};
    for (u64 idx = 0; idx < obj->mesh.vertices.count; idx++) {
		Vertex* v = &obj->mesh.vertices.data[idx];
        if (v->flags) continue;
        for (int k = 0; k < 3; ++k) {
            mn[k] = fminf(mn[k], v->position[k]);
            mx[k] = fmaxf(mx[k], v->position[k]);
        }
    }

	if(water_level_ratio > mx[1])
	{
		water_level_ratio = mx[1];
	}
		// Map station tide to a 0.0 - 1.0 ratio
	float min_expected_tide = -1.0f; // Lower datum (e.g. MLLW)
	float max_expected_tide =  5.0f; // High tide limit

	float normalized_tide = (water_level_ratio - min_expected_tide) / (max_expected_tide - min_expected_tide);
	normalized_tide = std::clamp(normalized_tide, 0.0f, 1.0f);

	// When placing the water plane inside the mesh bounding box:
	float mesh_min_y = mn[1];
	float mesh_max_y = mx[1];


	obj->middle_point.x = mn[0] + (mx[0] - mn[0]) * 0.5f;
	obj->middle_point.y = mn[1] + (mx[1] - mn[1]) * 0.5f;
	obj->middle_point.z = mn[2] + (mx[2] - mn[2]) * 0.5f;
// Note: you computed `target_water_y` above it, while `water_y` uses raw `water_level_ratio`
	// This guarantees low tide sits near the bottom and high tide reaches the peak:
	float target_water_y = mesh_min_y + (mesh_max_y - mesh_min_y) * normalized_tide;


    const float water_y = mn[1] + (mx[1] - mn[1]) * water_level_ratio;
    const float step_x  = (mx[0] - mn[0]) / (float)grid_res_x;
    const float step_z  = (mx[2] - mn[2]) / (float)grid_res_z;

    const glm::vec4 col(0.05f, 0.30f, 0.60f, 0.85f);
    const glm::vec3 up(0, 1, 0), sz(1), rot(0);

    size_t before = obj->mesh.vertices.count;

    for (uint32_t z = 0; z < grid_res_z; ++z)
    for (uint32_t x = 0; x < grid_res_x; ++x)
    {
        float x0 = mn[0] + x * step_x, x1 = x0 + step_x;
        float z0 = mn[2] + z * step_z, z1 = z0 + step_z;
        float u0 = (float)x / grid_res_x, u1 = (float)(x + 1) / grid_res_x;
        float t0 = (float)z / grid_res_z, t1 = (float)(z + 1) / grid_res_z;

        Vertex v00 = { col, glm::vec3(x0, water_y, z0), up, sz, rot, glm::vec2(u0, t0), 1u};
        Vertex v10 = { col, glm::vec3(x1, water_y, z0), up, sz, rot,  glm::vec2(u1, t0), 1u};
        Vertex v01 = { col, glm::vec3(x0, water_y, z1), up, sz, rot, glm::vec2(u0, t1), 1u};
        Vertex v11 = { col, glm::vec3(x1, water_y, z1), up, sz, rot, glm::vec2(u1, t1), 1u};

        // front (+Y)
        //obj->mesh.vertices.insert(obj->mesh.vertices.end(), {v00, v01, v10, v10, v01, v11});
		vertex_container_push(&obj->mesh.vertices, &v00);
		vertex_container_push(&obj->mesh.vertices, &v01);
		vertex_container_push(&obj->mesh.vertices, &v10);
		vertex_container_push(&obj->mesh.vertices, &v10);
		vertex_container_push(&obj->mesh.vertices, &v01);
		vertex_container_push(&obj->mesh.vertices, &v11);

         back (-Y), temporary: remove once you confirm it renders
        obj->mesh.vertices.insert(obj->mesh.vertices.end(), {v00, v10, v01, v10, v11, v01});
		vertex_container_push(&obj->mesh.vertices, &v00);
		vertex_container_push(&obj->mesh.vertices, &v10);
		vertex_container_push(&obj->mesh.vertices, &v01);
		vertex_container_push(&obj->mesh.vertices, &v10);
		vertex_container_push(&obj->mesh.vertices, &v11);
		vertex_container_push(&obj->mesh.vertices, &v01);


    }

    obj->mesh.vertex_count = (s64)obj->mesh.vertices.size();

}*/
void object_set_position(Object* obj, glm::vec3 position);
void object_set_rotation_x(Object* obj, f32 x);
void object_set_rotation_y(Object* obj, f32 x);
void object_set_rotation_z(Object* obj, f32 x);


int path_exists(const char* path)
{
	struct stat sb;
	return (stat(path, &sb) == 0);
}



Texture texture_init(const char* path, Texture_Type type)
{
	Texture texture{};

	if(path_exists(path) == 0)
	{
		fprintf(stderr, "Path to texture does not exist");
		return texture;
	}
	texture.path = STR8_LIT(path);
	texture.type = type;
		
	generate(&texture);
	
	return texture;
}

void generate(Texture* texture)
{
	stbi_set_flip_vertically_on_load(false);
	
	GLenum type = GL_TEXTURE_2D;

	unsigned char* data = stbi_load((char*)texture->path.string_data, (int*)&texture->width, (int*)&texture->height, (int*)&texture->channel_count, 0);	
	ASSERT(data, "Unable to load texture(Null) -> %s", texture->path.string_data);
	GLenum format = GL_RGB;
	GLenum internal_format = GL_RGB8;
	switch (texture->channel_count)
	{
		case 1: format = GL_RED;  internal_format = GL_R8;    break;
		case 2: format = GL_RG;   internal_format = GL_RG8;   break;
		case 3: format = GL_RGB;  internal_format = GL_RGB8;  break;
		case 4: format = GL_RGBA; internal_format = GL_RGBA8; break;
	}
	glGenTextures(1, &texture->texture_id);
	glBindTexture(type, texture->texture_id);


	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	glTexParameteri(type, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);	
	glTexParameteri(type, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(type, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(type, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	glTexImage2D(type, 0, internal_format, texture->width, texture->height, 0, format, GL_UNSIGNED_BYTE, data);

	stbi_image_free(data);
}

