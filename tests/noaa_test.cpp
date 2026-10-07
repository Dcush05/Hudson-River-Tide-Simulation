#include "api/api.hpp"
#include <iostream>

void require(bool condition) {
  if (!condition) throw std::runtime_error("NOAA test assertion failed");
}
int main(int argc, char**) {
  try {
    const auto station = parse_water_levels(R"({"metadata":{"id":"8518750","name":"The Battery","lat":"40.7006","lon":"-74.0142"},"data":[{"t":"2026-10-06 00:00","v":"1.234","q":"p","f":"0,0,0,0"},{"t":"2026-10-06 00:06","v":"","q":"p","f":"1,0,0,0"}]})");
    require(station.id == "8518750" && station.levels.size() == 2);
    require(station.levels[0].value == 1.234 && !station.levels[1].value);
    for (const auto json : {R"({"error":{"message":"No data was found"}})", "{", R"({"metadata":{}})"}) {
      bool rejected = false;
      try { (void)parse_water_levels(json); } catch (const std::runtime_error&) { rejected = true; }
      require(rejected);
    }
    std::cout << "Parser checks passed\n";
    if (argc > 1) {
      const Station live = noaa::get_water_levels("8518750");
      require(live.id == "8518750" && !live.levels.empty());
      std::cout << live.name << " (" << live.id << "): " << live.levels.size() << " typed observations\n";
      for (const auto& level : live.levels) if (level.value) {
        std::cout << level.time << " UTC: " << *level.value << " m above MLLW\n";
        return 0;
      }
      throw std::runtime_error("No usable heights returned");
    }
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
