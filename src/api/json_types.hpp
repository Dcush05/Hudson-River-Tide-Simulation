#pragma once
#include "../simdjson.h"
#include <charconv>
#include <cmath>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

struct WaterLevel {
  std::string time;
 // std::optional<double> value;
  double value;
  std::string quality;
  std::string flags;
};

struct Station {
  std::string id;
  std::string name;
  double latitude{};
  double longitude{};
  std::vector<WaterLevel> levels;
};

[[nodiscard]] inline Station parse_water_levels(std::string_view json) {
  auto number = [](std::string_view text) {
    double value{};
    auto result = std::from_chars(text.data(), text.data() + text.size(), value);
    if (result.ec != std::errc{} || result.ptr != text.data() + text.size() || !std::isfinite(value))
      throw std::runtime_error("Invalid NOAA number: " + std::string(text));
    return value;
  };
  try {
    simdjson::dom::parser parser;
    const auto document = parser.parse(json.data(), json.size()).value();
    simdjson::dom::element error;
    if (document["error"].get(error) == simdjson::SUCCESS)
      throw std::runtime_error("NOAA API error: " + std::string(error["message"].get_string().value()));
    const auto metadata = document["metadata"];
    Station station;
    station.id = metadata["id"].get_string().value();
    station.name = metadata["name"].get_string().value();
    station.latitude = number(metadata["lat"].get_string().value());
    station.longitude = number(metadata["lon"].get_string().value());
    for (auto entry : document["data"].get_array().value()) {
      WaterLevel level;

      level.time = entry["t"].get_string().value();

		//TEST: 
      auto value = entry["v"].get_string().value();
	  //NOTE:(Dylan) Might be better to eval the value itself instead of relying on optional, I ran into some problems because of optional
      if (!value.empty()) level.value = number(value);
      level.quality = entry["q"].get_string().value();
      level.flags = entry["f"].get_string().value();
      station.levels.push_back(std::move(level));
    }
    return station;
  } catch (const simdjson::simdjson_error& error) {
    throw std::runtime_error("Invalid NOAA response: " + std::string(error.what()));
  }
}
