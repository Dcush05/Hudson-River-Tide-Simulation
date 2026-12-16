#pragma once
#include "../simdjson.h"
#include <charconv>
#include <cmath>
#include <cstring>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>
#include "../utils.h"

struct WaterLevel {
  String8 time;
 // std::optional<double> value;
  String8 quality;
  String8 flags;
  f64 value;
};

#define MAX_WATER_LEVEL_COUNT 240 //we get timestamps for 6 minute intervals over 3 days. 10 * 24hr
struct WaterLevel_Container
{
  WaterLevel levels[MAX_WATER_LEVEL_COUNT];
  u64 count;
  u64 capacity;

};


enum Station_Status
{
	STATION_NOT_INITIALIZED = 0,
	STATION_INITIALIZED_FROM_REQUEST,
	STATION_INITIALIZED_FROM_MANUAL_PREDICTION
};



struct Station_Stats
{
	f32 current_high_tide;	
	f32 current_low_tide;
	f32 next_high_tide;
	String16 high_tide_time;	
	String16 low_tide_time;	
};

struct Station 
{
  WaterLevel_Container water_levels;
  Station_Stats stats;
  String8 id;
  String8 name;
  Station_Status type;
  f64 latitude{};
  f64 longitude{};
};

[[nodiscard]] inline Station parse_water_levels(Arena* arena, String8 json) {
  auto number = [](std::string_view text) {
    double value{};
    auto result = std::from_chars(text.data(), text.data() + text.size(), value);
    if (result.ec != std::errc{} || result.ptr != text.data() + text.size() || !std::isfinite(value))
      throw std::runtime_error("Invalid NOAA number: " + std::string(text));
    return value;
  };
  try {
    simdjson::dom::parser parser;
    const auto document = parser.parse(json.string_data, json.size).value(); //parse is expecting a escaped char*
    simdjson::dom::element error;
    if (document["error"].get(error) == simdjson::SUCCESS)
      throw std::runtime_error("NOAA API error: " + std::string(error["message"].get_string().value()));
    const auto metadata = document["metadata"];
    Station station{};
    station.id = string8_lit_fmt(arena, (char*)"%s", metadata["id"].get_string().value().data());
    station.name = string8_lit_fmt(arena, (char*)"%s", metadata["name"].get_string().value().data());
    station.latitude = number(metadata["lat"].get_string().value());
    station.longitude = number(metadata["lon"].get_string().value());
	station.water_levels.count = 0;
	station.water_levels.capacity = MAX_WATER_LEVEL_COUNT;
    for (auto entry : document["data"].get_array().value())
	{
	  if(station.water_levels.count >= MAX_WATER_LEVEL_COUNT)
		{
			fprintf(stderr, "Reached max of array, cant push levels to array\n");
			break;
		}
      WaterLevel level{};
	  u64* count = &station.water_levels.count;
	  level.time = string8_lit_fmt(arena, (char*)"%s", entry["t"].get_string().value().data());

      auto value = entry["v"].get_string().value();
      if (value.empty()) continue;
      level.value = number(value);
      level.quality = string8_lit_fmt(arena, (char*)"%s", entry["q"].get_string().value().data());
      level.flags = string8_lit_fmt(arena, (char*)"%s", entry["f"].get_string().value().data());
	  station.water_levels.levels[(*count)] = level;
	  (*count)++;
    }
	if (station.water_levels.count) station.type = STATION_INITIALIZED_FROM_REQUEST;
    return station;
  } catch (const simdjson::simdjson_error& error) {
    throw std::runtime_error("Invalid NOAA response: " + std::string(error.what()));
  }
}
