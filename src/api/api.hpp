#pragma once
#include "../platform/platform.h"
#include "json_types.hpp"
#include "../utils.h"
#include <cstring>
#include <memory>
#include <stdexcept>


struct Network_Packet
{
	String8 response;
	Network_Request_Status status;
};

namespace noaa {
inline size_t write_callback(char* ptr, size_t size, size_t count, void* userdata) noexcept {
  try {
    auto& output = *static_cast<std::string*>(userdata);
    constexpr size_t limit = 16 * 1024 * 1024;
    if (!size || output.size() > limit || count > (limit - output.size()) / size) return 0;
    const auto bytes = size * count;
    output.append(ptr, bytes);
    return bytes;
  } catch (...) { return 0; }
}

[[nodiscard]] inline Network_Packet get(Arena* arena, String8* url)
{
  Network_Packet packet;
  std::string response;
  packet.status = make_network_request(url, &response);	
  packet.response = string8_lit_fmt(arena, (char*)"%s", response.c_str());
  return packet;
}

// Observed heights in metres above MLLW; timestamps are station-local, not current velocities.
[[nodiscard]] inline Station get_water_levels(Arena* arena, std::string_view station_id = "8518750",
                                              std::string_view date = "recent") {
  if (station_id.size() != 7 || station_id.find_first_not_of("0123456789") != std::string_view::npos)
    throw std::invalid_argument("Station ID must have seven digits");
  if ((date != "today" && date != "recent") && (date.size() != 8 || date.find_first_not_of("0123456789") != std::string_view::npos))
    throw std::invalid_argument("Date must be today or YYYYMMDD");

  String8 url = string8_lit_fmt(arena, (char*)"https://api.tidesandcurrents.noaa.gov/api/prod/datagetter?date=%.*s&station=%.*s"
										  "&product=water_level&datum=MLLW&time_zone=lst_ldt&units=metric"
										  "&application=HudsonRiverTideSimulation&format=json", (int)date.size(), date.data(), (int)station_id.size(), station_id.data());
  Network_Packet packet = get(arena, &url);
  Station station{};
  if(packet.status == NETWORK_OK)
  {
	 try {
       station = parse_water_levels(arena, packet.response);
       if (std::string_view((char*)station.id.string_data, station.id.size) != station_id)
         return Station{};
     } catch (const std::runtime_error& error) {
       fprintf(stderr, "%s\n", error.what());
       return Station{};
     }
  }  
  return station;
}

[[nodiscard]] inline Station get_tide_currents(Arena* arena) { return get_water_levels(arena); }
}
