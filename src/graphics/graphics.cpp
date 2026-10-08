#include "Graphics.hpp"
#include "Object.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/trigonometric.hpp"
#include <iostream>  // Required for std::cerr
#include <fstream>   // Required for std::ifstream
#include <sstream>   // Required for std::stringstream (if using the buffer fix)
#include <string>    // Required for std::string


static std::string read_shader_source(const char* shader_path)
{
	std::ifstream inputFile(shader_path);
	if(!inputFile.is_open())
	{
		std::cerr << "Failed to open shader file\n";
		return "";
	}

//	std::string file_contents((std::stream))
	
    std::stringstream buffer;
	buffer << inputFile.rdbuf();

	inputFile.close();
//	std::cout << buffer.str();

	return buffer.str();
}



static GLuint compile_shader(const char* source, GLenum type) {

	 if (!source) {
        printf("Shader source is NULL!\n");
        return 0;
    }
	
    GLuint shader = glCreateShader(type);

	if (!shader) {
        printf("Failed to create shader of type %d\n", type);
        return 0;
    }

    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);
    
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char log[512];
        glGetShaderInfoLog(shader, 512, NULL, log);
        printf("Shader compilation failed: %s\n", log);
        return 0;
    }
    return shader;
}

Shader shader_init(const char* vertex_shader_path, const char* fragment_shader_path)
{


	if(!vertex_shader_path || !fragment_shader_path)
		return (Shader){};

	Shader shader{};

	shader.use = false;
	shader.cache.count = 0;
	const std::string vertex_shader_source = read_shader_source(vertex_shader_path);
	printf("Vertex shader: %s\n", vertex_shader_source.c_str());
	const std::string fragment_shader_source = read_shader_source(fragment_shader_path);
	printf("Fragment shader: %s\n", fragment_shader_source.c_str());

	GLuint vertex_shader_program = compile_shader(vertex_shader_source.c_str(), GL_VERTEX_SHADER);

	GLuint fragment_shader_program = compile_shader(fragment_shader_source.c_str(), GL_FRAGMENT_SHADER);

	shader.shader_program = glCreateProgram();
	glAttachShader(shader.shader_program, vertex_shader_program);
	glAttachShader(shader.shader_program, fragment_shader_program);

	glLinkProgram(shader.shader_program);
	int success = 0;
	glGetProgramiv(shader.shader_program, GL_LINK_STATUS, &success);
	if(!success)
	{
		char infolog[512];
		glGetProgramInfoLog(shader.shader_program, 512, NULL, infolog);
		fprintf(stderr,"Unable to initialize Shader program: %s\n", infolog);
		return (Shader){0};

	}

	glDeleteShader(vertex_shader_program);
	glDeleteShader(fragment_shader_program);
	
	return shader;
}
//void shader_create_program(Shader* shader);
void use(Shader* shader)
{
	glUseProgram(shader->shader_program);
}

GLint get_uniform_location(Shader* shader, const char* name)
{
	for(size_t i = 0; i < shader->cache.count; ++i)
	{

		if(strcmp(shader->cache.uniform_cache[i].name.c_str(), name) == 0)
		{
			return shader->cache.uniform_cache[i].uniform_type;
		}	
	}

	if(shader->cache.count >= UNIFORM_CACHE_COUNT)
	{
		printf("Allocated too many uniforms\n");
		return -1;
	}
	shader->cache.uniform_cache[shader->cache.count].uniform_type = glGetUniformLocation(shader->shader_program, name);
	shader->cache.uniform_cache[shader->cache.count].name = name;
	GLint uniform = shader->cache.uniform_cache[shader->cache.count].uniform_type;
	shader->cache.count++;
	return uniform;
}


void set_float(Shader* shader, const char* name, float value)
{
	GLint uniform = get_uniform_location(shader, name);
	if(uniform == -1)
	{
		printf("Unable to find uniform %s for float", name);
		return;
	}
	glUniform1f(uniform, value);		
}
void set_int(Shader* shader, const char* name, int value)
{
	GLint uniform = get_uniform_location(shader, name);
	if(uniform == -1)
	{
		printf("Unable to find uniform %s for int", name);
		return;
	}
	glUniform1i(uniform, value);	
}

void set_bool(Shader* shader, const char* name, bool value)
{
	GLint uniform = get_uniform_location(shader, name);
	if(uniform == -1)
	{
		printf("Unable to find uniform %s for bool", name);
		return;
	}
	glUniform1i(uniform, value);	
}

void set_vec2f(Shader* shader, const char* name, glm::vec2 value)
{
	GLint uniform = get_uniform_location(shader, name);
	if(uniform == -1)
	{
		printf("Unable to find uniform %s for vec2f", name);
		return;
	}
	glUniform2f(uniform, value[0], value[1]);	
}

void set_vec3f(Shader* shader, const char* name, glm::vec3 value)
{
	GLint uniform = get_uniform_location(shader, name);
	if(uniform == -1)
	{
		printf("Unable to find uniform %s for vec3f", name);
		return;
	}
	glUniform3f(uniform, value[0], value[1], value[2]);
}

void set_vec4f(Shader* shader, const char* name, glm::vec4 value)
{
	GLint uniform = get_uniform_location(shader, name);
	if(uniform == -1)
	{
		printf("Unable to find uniform %s for vec3f", name);
		return;
	}
	glUniform4f(uniform, value[0], value[1], value[2], value[3]);
}

void set_matrix4(Shader* shader, const char* name, glm::mat4 value)
{
	GLint uniform = get_uniform_location(shader, name);
	if(uniform == -1)
	{
		printf("Unable to find uniform %s for vec3f", name);
		return;
	}
	glUniformMatrix4fv(uniform, 1, GL_FALSE, glm::value_ptr(value));
}

void graphics_init(Graphics* graphics,  u64 window_width, u64 window_height)
{
	

	graphics->projection = glm::perspective(glm::radians(45.0f), (float)window_width / (float)window_height, 0.1f, 300.0f);
	graphics->shader = shader_init("assets/shader.vs", "assets/shader.fs");
	ASSERT(graphics->shader.shader_program != 0, "Failed to initialize shader program");
	/*if (graphics->shader.shader_program == 0)
    {
        printf("Failed to initialize shader\n");
        exit(0);
    }*/

}

void graphics_setup(Graphics* graphics)
{
	graphics->object = object_init();
	//object_generate_from_file(&graphics->object, "assets/low-polytestterrain.obj");
	//object_generate_water(&graphics->object, 0.15f, 68, 68);


/*	glGenVertexArrays(1, &graphics->object.mesh.vao);
	glBindVertexArray(graphics->object.mesh.vao);

	glGenBuffers(1, &graphics->object.mesh.vbo);
	glBindBuffer(GL_ARRAY_BUFFER, graphics->object.mesh.vbo);
	glBufferData(GL_ARRAY_BUFFER,
			  graphics->object.mesh.vertex_count * sizeof(Vertex),
			  graphics->object.mesh.vertices.data(), GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));

	glEnableVertexAttribArray(1);	
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normals));


	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));

	glEnableVertexAttribArray(3);
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tex_coords));

	glEnableVertexAttribArray(4);
	glVertexAttribPointer(4, 1, GL_UNSIGNED_INT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, is_water_vertex));






	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);*/
	
}

void graphics_update(Graphics* graphics)
{
   /* use(&graphics->shader);
	graphics->object.model = glm::mat4(1.0f);
    graphics->object.model = glm::translate(graphics->object.model, glm::vec3(0.0f, -0.6f, -35.f));
	graphics->object.model = glm::rotate(graphics->object.model, glm::radians(graphics->object.rotation.z), glm::vec3(0.0f,0.0f,1.0f));
	graphics->object.model = glm::rotate(graphics->object.model, glm::radians(graphics->object.rotation.y), glm::vec3(0.0f,1.0f,0.0f));
	graphics->object.model = glm::rotate(graphics->object.model, glm::radians(graphics->object.rotation.x), glm::vec3(1.0f,0.0f,0.0f));
    glEnable(GL_DEPTH_TEST);
	set_matrix4(&graphics->shader, "projection", graphics->projection);
    //set_matrix4(&gr, "view", view);
    set_matrix4(&graphics->shader, "model", graphics->object.model);*/
}


void graphics_render(Graphics* graphics)
{
	glBindVertexArray(graphics->object.mesh.vao);
	glDrawArrays(GL_TRIANGLES, 0, graphics->object.mesh.vertex_count);
	glBindVertexArray(0);
	


}

