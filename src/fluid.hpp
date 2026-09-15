#pragma once

#include <cstddef>
#include <vector>

struct Cell {
  float water_depth = 0.0f;

  float velocity_x = 0.0f;
  float velocity_y = 0.0f;

  float pressure = 0.0f;
  float density = 1000.0f;
  float viscosity = 0.0f;
};

class Fluid {
public:
  Fluid(size_t width, size_t height) : width(width), height(height) {
    grid.resize(width * height);
  }

  Cell &getCell(size_t x, size_t y) { return grid[y * width + x]; }

  void step(float dt) {}

private:
  size_t width;
  size_t height;
  std::vector<Cell> grid;
};
