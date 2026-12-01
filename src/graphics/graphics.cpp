#include "Graphics.hpp"
#include "Object.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/ext/vector_float4.hpp"
#include "glm/trigonometric.hpp"
#include <iostream>  
#include <fstream>   
#include <sstream>   
#include <string>    
#include <freetype/freetype.h>

//TODO: Use scratch arena and non terminated strings instead for shader code.... NO MORE STD::STRING!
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
//	printf("Vertex shader: %s\n", vertex_shader_source.c_str());
	const std::string fragment_shader_source = read_shader_source(fragment_shader_path);
//	printf("Fragment shader: %s\n", fragment_shader_source.c_str());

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

void graphics_init(Graphics* graphics,  u64 window_width, u64 window_height, bool is_3d)
{
	
	if(is_3d)
	{

		graphics->projection = glm::perspective(glm::radians(45.0f), (float)window_width / (float)window_height, 0.1f, 1000.0f);
	}else{
		graphics->projection = glm::ortho(0.0f, (float)window_width, (float)window_height, 0.0f, -1.0f, 1.0f);

	}
	graphics->shader = shader_init("assets/shader.vs", "assets/shader.fs");
	ASSERT(graphics->shader.shader_program != 0, "Failed to initialize shader program");
	graphics->ui_shader = shader_init("assets/ui_shader.vs", "assets/ui_shader.fs");
	ASSERT(graphics->ui_shader.shader_program != 0, "Failed to initialize shader program");
	
	/*if (graphics->shader.shader_program == 0)
	
    {
        printf("Failed to initialize shader\n");
        exit(0);
    }*/

}

void graphics_setup(Graphics* graphics)
{
	//graphics->object = object_init();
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

Font_Renderer font_renderer_init(char* path, unsigned int size, mat4* projection)
{
	Font_Renderer new_font_renderer{};

	new_font_renderer.path = strdup(path);

	new_font_renderer.projection = *projection;
	new_font_renderer.character_count = 0;

	if(FT_Init_FreeType(&new_font_renderer.ft_lib))
	{
		fprintf(stderr, "Unable to init free type library\n");
		return (Font_Renderer){0};
	}

	if(FT_New_Face(new_font_renderer.ft_lib,new_font_renderer.path, 0, &new_font_renderer.ft_face))
	{
		fprintf(stderr, "Unable to Load font\n");
		return (Font_Renderer){0};

	}
	fprintf(stderr, "Font: %s loaded successfully\n", new_font_renderer.path);
	FT_Set_Pixel_Sizes(new_font_renderer.ft_face, 0, size);  

	new_font_renderer.ascent = new_font_renderer.ft_face->size->metrics.ascender >> 6;

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1); // disable byte-alignment restriction

	for(u16 c = 0; c < MAX_CHARACTERS; ++c)
	{
		if(FT_Load_Char(new_font_renderer.ft_face, c, FT_LOAD_RENDER))
			{
				fprintf(stderr, "Unable to Load Glyph\n");
				return (Font_Renderer){0};
			}
			GLuint tex;
			glGenTextures(1, &tex);
		    glBindTexture(GL_TEXTURE_2D, tex);


			glTexImage2D(
				GL_TEXTURE_2D,
				0,
				GL_R8,
				new_font_renderer.ft_face->glyph->bitmap.width,
				new_font_renderer.ft_face->glyph->bitmap.rows,
				0,
				GL_RED,
				GL_UNSIGNED_BYTE,
				new_font_renderer.ft_face->glyph->bitmap.buffer
			);
			// set texture options
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		
			// now store character for later use
		    ivec2 size = {new_font_renderer.ft_face->glyph->bitmap.width, new_font_renderer.ft_face->glyph->bitmap.rows};
		    ivec2 bearing = {new_font_renderer.ft_face->glyph->bitmap_left, new_font_renderer.ft_face->glyph->bitmap_top};

			
			character character = {
				.texture_id = tex, 
				.size = {new_font_renderer.ft_face->glyph->bitmap.width, new_font_renderer.ft_face->glyph->bitmap.rows},
				.bearing = {new_font_renderer.ft_face->glyph->bitmap_left, new_font_renderer.ft_face->glyph->bitmap_top},
				.advance = (unsigned int)new_font_renderer.ft_face->glyph->advance.x
			};
			if (c < MAX_CHARACTERS) 
			{
				new_font_renderer.characters[c] = character;
				new_font_renderer.character_count++;
			}
		

		}
	new_font_renderer.line_height = (new_font_renderer.ft_face->size->metrics.height >> 6);
	FT_Done_Face(new_font_renderer.ft_face);
	FT_Done_FreeType(new_font_renderer.ft_lib);
	glGenVertexArrays(1, &new_font_renderer.font_VAO);
	glGenBuffers(1, &new_font_renderer.font_VBO);
	glBindVertexArray(new_font_renderer.font_VAO);
	glBindBuffer(GL_ARRAY_BUFFER, new_font_renderer.font_VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);     
	new_font_renderer.font_shader = shader_init("assets/font_shader.vs", "assets/font_shader.fs");
	return new_font_renderer;
}
void render_text(Font_Renderer* renderer, const u8* text, float x, float y, float scale, Color color)
{

	use(&renderer->font_shader);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_CULL_FACE);
	vec4 _color = glm::vec4(color.x, color.y, color.w, color.h);
	
    set_vec4f(&renderer->font_shader, "textColor", _color);
    set_int(&renderer->font_shader, "text", 0);
    set_matrix4(&renderer->font_shader, "projection", renderer->projection);
    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(renderer->font_VAO);
    //int ascent = renderer->ft_face->size->metrics.ascender >> 6;
    
// Iterate through each character
//	float xpos = x;
//	float ypos = y;
	float start_x = x;

	for (const u8* p = text; *p; ) // Removed ++p from here so we control the step size
	{
    u32 codepoint = 0;
    int bytes_to_advance = 1;

    // Decode UTF-8 on the fly
    if ((*p & 0x80) == 0) 
    {
        // 1-byte standard ASCII (0x00 to 0x7F)
        codepoint = *p;
        bytes_to_advance = 1;
    }
    else if ((*p & 0xE0) == 0xC0) 
    {
        // 2-byte Spanish character (e.g., ñ, á, é)
        codepoint = ((*p & 0x1F) << 6) | (*(p + 1) & 0x3F);
        bytes_to_advance = 2;
    }
    else if ((*p & 0xF0) == 0xE0) 
    {
        // 3-byte character (just in case)
        codepoint = ((*p & 0x0F) << 12) | ((*(p + 1) & 0x3F) << 6) | (*(p + 2) & 0x3F);
        bytes_to_advance = 3;
    }
    else 
    {
        // Invalid byte, skip safely
        p++;
        continue;
    }

    // Handle newline using the decoded codepoint
    if (codepoint == '\n')
    {
        x = start_x;
        y += renderer->line_height * scale;
        p += bytes_to_advance;
        continue;
    }

    // Safety check against your MAX_CHARACTERS array size
    if (codepoint >= MAX_CHARACTERS) 
    {
        p += bytes_to_advance;
        continue;
    }

    character ch = renderer->characters[codepoint];

   // float xpos = x + ch.bearing[0] * scale;
    //float ypos = y + (renderer->ascent - ch.bearing[1]) * scale;

    //float w = ch.size[0] * scale;
    //float h = ch.size[1] * scale;
	// Inside render_text loop, modify position calculations:
	float xpos = roundf(x + ch.bearing[0] * scale);
	float ypos = roundf(y + (renderer->ascent - ch.bearing[1]) * scale);

	float w = roundf(ch.size[0] * scale);
	float h = roundf(ch.size[1] * scale);

    float vertices[6][4] = {
        { xpos,     ypos + h,   0.0f, 0.0f },
        { xpos,     ypos,       0.0f, 1.0f },
        { xpos + w, ypos,       1.0f, 1.0f },

        { xpos,     ypos + h,   0.0f, 0.0f },
        { xpos + w, ypos,       1.0f, 1.0f },
        { xpos + w, ypos + h,   1.0f, 0.0f }
    };

    glBindTexture(GL_TEXTURE_2D, ch.texture_id);

    glBindBuffer(GL_ARRAY_BUFFER, renderer->font_VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glDrawArrays(GL_TRIANGLES, 0, 6);

    x += (ch.advance >> 6) * scale;  // Bitshift by 6 to get pixels from 1/64 pixels

    // Advance pointer by the exact number of bytes this character took up (1 or 2)
    p += bytes_to_advance;
}

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE);


	
}


float measure_text_width(Font_Renderer* renderer, const u8* text, float scale)
{
	if(!text)
		return 0.0f;

	float line_width = 0.0f;
	float max_width = 0.0f;
	for(const u8* p = text; *p; )
	{
		u32 codepoint = 0;
		int bytes_to_advance = 1;
		// Same UTF-8 decoding as render_text
		if((*p & 0x80) == 0)
		{
			codepoint = *p;
		}else if((*p & 0xE0) == 0xC0)
		{
			codepoint = ((*p & 0x1F) << 6) | (*(p + 1) & 0x3F);
			bytes_to_advance = 2;
		}else if((*p & 0xF0) == 0xE0)
		{
			codepoint = ((*p & 0x0F) << 12) | ((*(p + 1) & 0x3F) << 6) | (*(p + 2) & 0x3F);
			bytes_to_advance = 3;
		}else
		{
			p++;
			continue;
		}

		if(codepoint == '\n')
		{
			if(line_width > max_width) max_width = line_width;
			line_width = 0.0f;
		}else if(codepoint < MAX_CHARACTERS)
		{
			line_width += (renderer->characters[codepoint].advance >> 6) * scale;
		}
		p += bytes_to_advance;
	}
	return line_width > max_width ? line_width : max_width;
}


void destroy_font_renderer(Font_Renderer* renderer)
{
	memset((void*)&renderer->font_shader,0, sizeof(Shader));
	FT_Done_Face(renderer->ft_face);
	FT_Done_FreeType(renderer->ft_lib);
	arena_free(&renderer->arena);
	glDeleteVertexArrays(1, &renderer->font_VAO);
	glDeleteBuffers(1,&renderer->font_VBO);




}
