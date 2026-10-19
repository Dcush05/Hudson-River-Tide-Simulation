#pragma once
#include "json_types.hpp"
#include "../utils.h"
#include <cstring>
#include <curl/curl.h>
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

[[nodiscard]] inline String8 get(Arena* arena, String8* url) {
  struct Runtime {
    Runtime() {
      if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK)
        throw std::runtime_error("curl_global_init failed");
    }
    ~Runtime() { curl_global_cleanup(); }
  };
  static const Runtime runtime;
  std::unique_ptr<CURL, decltype(&curl_easy_cleanup)> curl(curl_easy_init(), curl_easy_cleanup);
  if (!curl) throw std::runtime_error("curl_easy_init failed");
  std::string response;
  auto set = [&](CURLoption option, auto value) {
    const auto result = curl_easy_setopt(curl.get(), option, value);
    if (result != CURLE_OK) throw std::runtime_error(curl_easy_strerror(result));
  };
  set(CURLOPT_URL, url->string_data);
  set(CURLOPT_WRITEFUNCTION, write_callback);
  set(CURLOPT_WRITEDATA, &response);
  set(CURLOPT_PROTOCOLS_STR, "https");
  set(CURLOPT_CONNECTTIMEOUT, 10L);
  set(CURLOPT_TIMEOUT, 30L);
  set(CURLOPT_USERAGENT, "HudsonRiverTideSimulation/1.0");
  const auto result = curl_easy_perform(curl.get());
  if (result != CURLE_OK)
    throw std::runtime_error("NOAA request failed: " + std::string(curl_easy_strerror(result)));
  long status{};
  if (curl_easy_getinfo(curl.get(), CURLINFO_RESPONSE_CODE, &status) != CURLE_OK || status != 200)
    throw std::runtime_error("NOAA returned HTTP " + std::to_string(status));
  String8 response_str8 = string8_lit_fmt(arena, (char*)"%s", response.c_str());
 // printf("Json is: %s", response_str8.string_data);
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
