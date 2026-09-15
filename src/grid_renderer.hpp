#pragma once

#include <cstdint>
#include <vector>

class GridRenderer {
public:
  static constexpr int WIDTH = 160;
  static constexpr int HEIGHT = 120;

  GridRenderer() : pixels(WIDTH * HEIGHT * 4) {}

  bool initialize();
  void update(float time);
  void render();
  void destroy();

private:
  unsigned int texture{};
  unsigned int program{};
  unsigned int vao{};

  std::vector<std::uint8_t> pixels;
};
