#include "grid_renderer.hpp"
#include "platform/platform.h"

#include <cmath>
#include <cstdio>

namespace {

unsigned int compile_shader(unsigned int type, const char *source) {
  unsigned int shader = glCreateShader(type);

  glShaderSource(shader, 1, &source, nullptr);
  glCompileShader(shader);

  int success;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    char message[1024];
    glGetShaderInfoLog(shader, sizeof(message), nullptr, message);
    std::fprintf(stderr, "Shader compilation failed: %s\n", message);
  }

  return shader;
}

unsigned int create_program() {
  const char *vertex_source = R"(
        #version 330 core

        out vec2 texture_coordinate;

        const vec2 positions[3] = vec2[](
            vec2(-1.0, -1.0),
            vec2( 3.0, -1.0),
            vec2(-1.0,  3.0)
        );

        void main() {
            vec2 position = positions[gl_VertexID];
            texture_coordinate = position * 0.5 + 0.5;
            gl_Position = vec4(position, 0.0, 1.0);
        }
    )";

  const char *fragment_source = R"(
      #version 330 core

      in vec2 texture_coordinate;
      out vec4 output_color;

      uniform sampler2D grid_texture;

      void main() {
          output_color = texture(grid_texture, texture_coordinate);
      }
    )";

  unsigned int vertex_shader = compile_shader(GL_VERTEX_SHADER, vertex_source);
  unsigned int fragment_shader =
      compile_shader(GL_FRAGMENT_SHADER, fragment_source);

  unsigned int program = glCreateProgram();

  glAttachShader(program, vertex_shader);
  glAttachShader(program, fragment_shader);
  glLinkProgram(program);

  glDeleteShader(vertex_shader);
  glDeleteShader(fragment_shader);

  return program;
}

} // namespace

bool GridRenderer::initialize() {
  program = create_program();

  // A VAO must be bound when drawing with a core OpenGL context.
  glGenVertexArrays(1, &vao);

  glGenTextures(1, &texture);
  glBindTexture(GL_TEXTURE_2D, texture);

  // Keep individual cells sharp.
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, WIDTH, HEIGHT, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, nullptr);

  glUseProgram(program);
  glUniform1i(glGetUniformLocation(program, "grid_texture"), 0);

  return true;
}

void GridRenderer::update(float time) {
  for (int y = 0; y < HEIGHT; ++y) {
    for (int x = 0; x < WIDTH; ++x) {
      const int offset = (y * WIDTH + x) * 4;

      // Temporary animated data. Replace this with cell values later.
      const float wave = 0.5f + 0.5f * std::sin(time + x * 0.08f + y * 0.04f);

      pixels[offset + 0] = 0;
      pixels[offset + 1] = static_cast<std::uint8_t>(wave * 160.0f);
      pixels[offset + 2] = static_cast<std::uint8_t>(80.0f + wave * 175.0f);
      pixels[offset + 3] = 255;
    }
  }

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, texture);

  glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, WIDTH, HEIGHT, GL_RGBA,
                  GL_UNSIGNED_BYTE, pixels.data());
}

void GridRenderer::render() {
  glUseProgram(program);

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, texture);

  glBindVertexArray(vao);
  glDrawArrays(GL_TRIANGLES, 0, 3);
}

void GridRenderer::destroy() {
  if (texture)
    glDeleteTextures(1, &texture);

  if (vao)
    glDeleteVertexArrays(1, &vao);

  if (program)
    glDeleteProgram(program);

  texture = 0;
  vao = 0;
  program = 0;
}
