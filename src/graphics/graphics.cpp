#include "Graphics.hpp"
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

Shader shader_init(const char* vertex_shader_source, const char* fragment_shader_source)
{


	if(!vertex_shader_source || !fragment_shader_source)
		return (Shader){};

	Shader shader{};

	shader.use = false;
	shader.cache.count = 0;

	GLuint vertex_shader_program = compile_shader(vertex_shader_source, GL_VERTEX_SHADER);
	GLuint fragment_shader_program = compile_shader(fragment_shader_source, GL_FRAGMENT_SHADER);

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
		printf("Unable to find uniform %s for int", name);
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


