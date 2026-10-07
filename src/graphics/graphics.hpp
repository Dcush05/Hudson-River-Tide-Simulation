#pragma once
#include "../platform/platform.h"
#include "glm/ext/matrix_clip_space.hpp"
#include <cstdint>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include "Camera.hpp"

#include "Object.hpp"


struct Uniform_Cache
{
	std::string name;
	GLint uniform_type;
};



#define UNIFORM_CACHE_COUNT 125

typedef struct
{
	Uniform_Cache uniform_cache[UNIFORM_CACHE_COUNT]; 	
	size_t count;
}Uniform_Cache_Data;


struct Shader
{
	Uniform_Cache_Data cache;
	size_t id;
	GLuint shader_program;
	bool use;

};


Shader shader_init(const char* vertex_path, const char* fragment_path);
//void shader_create_program(Shader* shader);
void use(Shader* shader);
GLint get_uniform_location(Shader* shader, const char* name);
void set_float(Shader* shader, const char* name, float value);
void set_int(Shader* shader, const char* name, int value);
void set_bool(Shader* shader, const char* name, bool value);
void set_vec2f(Shader* shader, const char* name, glm::vec2 value);
void set_vec3f(Shader* shader, const char* name, glm::vec3 value);
void set_vec4f(Shader* shader, const char* name, glm::vec4 value);
void set_matrix4(Shader* shader, const char* name, glm::mat4 value);


enum Command_Buffer_Type
{
	COMMAND_NIL = 0,
	COMMAND_CLEAR,
	COMMAND_VIEWPORT,
};



struct Graphics
{
	Shader shader;
	Object object;
	glm::mat4 projection;
	glm::mat4 view;
	u64 quad_vao;
	u64 quad_vbo;
	u64 quad_ebo;
};



void graphics_init(Graphics* graphics,  u64 window_width, u64 window_height);
void graphics_setup(Graphics* graphics);
void graphics_update(Graphics* graphics);
void graphics_render(Graphics* graphics);

