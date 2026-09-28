#pragma once
#include "../platform/platform.h"
#include "glm/ext/matrix_clip_space.hpp"
#include <cstdint>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>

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

static const char* water_vertex_shader_source = R"(#version 300 es
precision highp float;

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec4 aColor;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform float uTime;
uniform float speed;
uniform float frequency;
uniform float wave_number;
uniform float amplitude;

out vec3 vWorldPos;
out vec3 vNormal;
out vec4 vColor;

float calculate_wave(vec2 pos, float time)
{
    // Directional sinusoidal wave
    return amplitude * sin((pos.x * wave_number) + (pos.y * wave_number) + (frequency * time));
}

void main()
{
    vec3 displacedPos = aPos;
    displacedPos.y += calculate_wave(aPos.xz, uTime * speed);

    // Dynamic normal calculation approximation for displaced water
    float d = 0.1;
    float waveR = calculate_wave(vec2(aPos.x + d, aPos.z), uTime * speed);
    float waveD = calculate_wave(vec2(aPos.x, aPos.z + d), uTime * speed);
    vec3 tangentX = vec3(d, waveR - (displacedPos.y - aPos.y), 0.0);
    vec3 tangentZ = vec3(0.0, waveD - (displacedPos.y - aPos.y), d);
    vec3 calcNormal = normalize(cross(tangentZ, tangentX));

    vec4 worldPos = model * vec4(displacedPos, 1.0);
    vWorldPos = worldPos.xyz;
    vNormal = mat3(model) * calcNormal;
    vColor = aColor;

    // Use view and displacedPos!
    gl_Position = projection * view * worldPos;
}
)";


static const char* water_fragment_shader_source = R"(#version 300 es
precision mediump float;

in vec3 vWorldPos;
in vec3 vNormal;
in vec4 vColor;

out vec4 fragColor;

void main()
{
    vec3 lightDir = normalize(vec3(0.3, 1.0, 0.4));
    vec3 normal = normalize(vNormal);

    float diff = max(dot(normal, lightDir), 0.2);
    vec3 diffuse = vColor.rgb * diff;

    // Subtle specular highlight on wave crests
    vec3 viewDir = normalize(-vWorldPos);
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0) * 0.4;

    fragColor = vec4(diffuse + vec3(spec), vColor.a);
}
)";
class Graphics
{
public:
    Object* water = nullptr;    

    Graphics(const int screen_width, const int screen_height)
    {
        // Increase far plane to 300.0f so the 100x100 mesh isn't clipped
        projection = glm::perspective(glm::radians(45.0f), (float)screen_width / (float)screen_height, 0.1f, 300.0f);
        quad_shader = shader_init(water_vertex_shader_source, water_fragment_shader_source);                    
        
        if (quad_shader.shader_program == 0)
        {
            printf("Failed to initialize shader\n");
            exit(0);
        }

        water = new Object(MeshType::FlatPlane, 64, 100.0f, glm::vec2(0.0f, 0.0f), glm::vec4(0.0f, 0.35f, 0.7f, 0.85f));

        glGenVertexArrays(1, &quad_vao);
        glGenBuffers(1, &quad_vbo);
        glGenBuffers(1, &quad_ebo);

        glBindVertexArray(quad_vao);

        glBindBuffer(GL_ARRAY_BUFFER, quad_vbo);
        glBufferData(GL_ARRAY_BUFFER, water->get_mesh().vertices.size() * sizeof(Vertex), water->get_mesh().vertices.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, quad_ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, water->get_mesh().indices.size() * sizeof(uint32_t), water->get_mesh().indices.data(), GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));

        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normals));

        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));

        glBindVertexArray(0);        
    }

    ~Graphics() { delete water; }

    void update(float dt, float tide_elevation = 0.0f)
    {
        use(&quad_shader);
        glEnable(GL_DEPTH_TEST);

        static float total_time = 0.0f;
        total_time += dt;

        glm::vec3 camera_pos = glm::vec3(0.0f, 35.0f, 65.0f);
        glm::vec3 look_target = glm::vec3(0.0f, 0.0f, 0.0f);
        glm::vec3 up_vector   = glm::vec3(0.0f, 1.0f, 0.0f);
        view = glm::lookAt(camera_pos, look_target, up_vector);

        // Translate Y by tide_elevation to control river height from your API data
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, tide_elevation, 0.0f));

        // Pass matrices
        set_matrix4(&quad_shader, "projection", projection);
        set_matrix4(&quad_shader, "view", view);
        set_matrix4(&quad_shader, "model", model);

        // Wave parameters (calibrated to the 100m grid scale)
        set_float(&quad_shader, "uTime", total_time);
        set_float(&quad_shader, "speed", 1.5f);
        set_float(&quad_shader, "frequency", 1.2f);
        set_float(&quad_shader, "wave_number", 0.15f); // Smaller value = wider, more realistic river waves
        set_float(&quad_shader, "amplitude", 0.4f);   // Wave peak height
    }

    void render_sim()
    {
        glBindVertexArray(quad_vao);
        glDrawElements(GL_TRIANGLES, (GLsizei)water->get_mesh().indices.size(), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }

private:
    Shader quad_shader;
    glm::mat4 projection;
    glm::mat4 view;
    unsigned int quad_vao;
    unsigned int quad_vbo;
    unsigned int quad_ebo;
};
