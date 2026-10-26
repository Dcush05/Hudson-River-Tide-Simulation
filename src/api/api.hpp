#pragma once
#include "../platform/platform.h"
#include "json_types.hpp"
#include "../utils.h"
#include <cstring>
#include <memory>
#include <stdexcept>

namespace noaa {
inline size_t write_callback(char* ptr, size_t size, size_t count, void* userdata) noexcept {
  try {
    auto& output = *static_cast<std::string*>(userdata);
    const auto bytes = size * count;
    if (bytes > 16 * 1024 * 1024 - output.size()) return 0;
    output.append(ptr, bytes);
    return bytes;
  } catch (...) { return 0; }
}

[[nodiscard]] inline String8 get(Arena* arena, String8* url)
{
	
  std::string response;
  make_network_request(url, &response);	
  String8 response_str8 = string8_lit_fmt(arena, (char*)"%s", response.c_str());
  return response_str8;
}

// Observed heights in metres above MLLW; timestamps are UTC, not current velocities.
[[nodiscard]] inline Station get_water_levels(Arena* arena, std::string_view station_id = "8518750",
                                              std::string_view date = "recent") {
  if (station_id.size() != 7 || station_id.find_first_not_of("0123456789") != std::string_view::npos)
    throw std::invalid_argument("Station ID must have seven digits");
  if ((date != "today" && date != "recent") && (date.size() != 8 || date.find_first_not_of("0123456789") != std::string_view::npos))
    throw std::invalid_argument("Date must be today or YYYYMMDD");

  String8 url = string8_lit_fmt(arena, (char*)"https://api.tidesandcurrents.noaa.gov/api/prod/datagetter?date=%s&station=%s"
										  "&product=water_level&datum=MLLW&time_zone=lst_ldt&units=metric"
										  "&application=HudsonRiverTideSimulation&format=json", date.data(),  station_id.data());

  
  return parse_water_levels(arena, get(arena, &url));
}

[[nodiscard]] inline Station get_tide_currents(Arena* arena) { return get_water_levels(arena); }
}
