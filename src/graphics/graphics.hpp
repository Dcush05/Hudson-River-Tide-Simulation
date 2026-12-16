#pragma once
#include "../platform/platform.h"
#include "glm/ext/matrix_clip_space.hpp"
#include <cstdint>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include "Camera.hpp"
#include <ft2build.h>
#include FT_FREETYPE_H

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
	Shader ui_shader;
	Object object;
	Orbit_Camera camera;
	glm::mat4 projection3d;
	glm::mat4 projection2d;
	GLuint quad_vao;
	GLuint quad_vbo;
	GLuint quad_ebo;
};



void graphics_init(Graphics* graphics,  u64 window_width, u64 window_height);
void graphics_setup(Graphics* graphics);
void graphics_update(Graphics* graphics);
void graphics_render(Graphics* graphics);


#define MAX_CHARACTERS 256
typedef struct
{
	ivec2 size;
	ivec2 bearing;
	unsigned int texture_id;
	unsigned int advance;
}character;

typedef struct
{
	
	Shader font_shader;
	character characters[MAX_CHARACTERS];
	mat4 projection;
	FT_Library ft_lib;
	FT_Face ft_face;
	Arena arena;
	char* path;
	unsigned int font_VAO;
	unsigned int font_VBO;
	unsigned int texture;
	int ascent;
	u32 character_count;
	f32 line_height;
		

}Font_Renderer;

Font_Renderer font_renderer_init(char* path, unsigned int size, mat4* projection);
void render_text(Font_Renderer* renderer, const u8* text, float x, float y, float scale, Color color);
float measure_text_width(Font_Renderer* renderer, const u8* text, float scale);
void destroy_font_renderer(Font_Renderer* renderer);


