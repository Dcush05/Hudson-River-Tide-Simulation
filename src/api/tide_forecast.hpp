#pragma once

#include "api.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <ctime>

namespace noaa {
inline constexpr int tide_step_minutes = 6;
inline constexpr int tide_steps = 24 * 60 / tide_step_minutes;
inline constexpr int tide_profile_samples = 65;
using TideProfile = std::array<float, tide_profile_samples>;

struct TideGauge {
    const char* id;
    const char* name;
    double latitude;
};

// These NOAA station latitudes place the gauges on the schematic north-south reaches.
inline constexpr TideGauge tide_gauges[] = {
    {"8518750", "The Battery", 40.7006},
    {"8518903", "Spuyten Duyvil", 40.8783},
    {"8518934", "Beacon", 41.5000},
    {"8518962", "Turkey Point", 42.0139},
};
inline constexpr int tide_gauge_count = std::size(tide_gauges);
inline constexpr int reach_count = 2;
inline constexpr int reach_endpoints[reach_count + 1] = {0, 2, 3};

struct TideEvent {
    double minute;
    double metres;
    bool high;
};

struct TideFrame {
    std::array<float, tide_gauge_count> station_heights{};
    TideProfile surface[reach_count]{};
    float crest[reach_count]{-1.0f, -1.0f};
    int crest_segment[reach_count]{-1, -1};
};

struct TideForecast {
    std::array<TideFrame, tide_steps + 1> frames{};
    double start_minute{};
    TideEvent observations[reach_count]{};
    bool available{};
};

inline double utc_minute(std::string_view stamp)
{
    using namespace std::chrono;
    if (stamp.size() != 16 || stamp[4] != '-' || stamp[7] != '-' ||
        stamp[10] != ' ' || stamp[13] != ':')
        throw std::runtime_error("Invalid NOAA timestamp");

    auto parse_field = [&](size_t start, size_t length) {
        int number{};
        const char* first = stamp.data() + start;
        const auto result = std::from_chars(first, first + length, number);
        if (result.ec != std::errc{} || result.ptr != first + length || number < 0)
            throw std::runtime_error("Invalid NOAA timestamp field");
        return number;
    };
    const year_month_day date = year{parse_field(0, 4)} /
        parse_field(5, 2) / parse_field(8, 2);
    const int hour = parse_field(11, 2);
    const int minute = parse_field(14, 2);
    if (!date.ok() || hour >= 24 || minute >= 60)
        throw std::runtime_error("Invalid NOAA date or time");
    return duration_cast<minutes>(sys_days{date}.time_since_epoch()).count() + hour * 60 + minute;
}

inline void format_utc(double minute, const char* format, char* output, size_t capacity)
{
    const auto seconds = static_cast<std::time_t>(std::floor(minute) * 60);
    std::tm utc{};
#if defined(_WIN32) && !defined(__EMSCRIPTEN__)
    const bool valid = gmtime_s(&utc, &seconds) == 0;
#else
    const bool valid = gmtime_r(&seconds, &utc) != nullptr;
#endif
    if (!valid || !std::strftime(output, capacity, format, &utc))
        throw std::runtime_error("Could not format UTC time");
}

inline std::vector<TideEvent> fetch_tide_series(const std::string& parameters, bool prediction)
{
    std::string endpoint = "https://api.tidesandcurrents.noaa.gov/api/prod/datagetter?"
        "format=json&units=metric&datum=MLLW&time_zone=gmt&application=HudsonRiverTideSimulation&";
    endpoint += parameters;
    String8 url = STR8_LIT(endpoint.data());
    std::string response;
    make_network_request(&url, &response);

    simdjson::dom::parser parser;
    const auto json = parser.parse(response).value();
    simdjson::dom::element error;
    if (json["error"].get(error) == simdjson::SUCCESS)
        throw std::runtime_error(std::string(error["message"].get_string().value()));

    std::vector<TideEvent> events;
    const auto key = prediction ? "predictions" : "data";
    for (auto entry : json[key].get_array().value()) {
        const auto raw = entry["v"].get_string().value();
        double value{};
        if (raw.empty() && !prediction)
            continue;
        const auto result = std::from_chars(raw.data(), raw.data() + raw.size(), value);
        if (result.ec != std::errc{} || result.ptr != raw.data() + raw.size() || !std::isfinite(value))
            throw std::runtime_error("Invalid NOAA water level");
        const auto type = prediction ? entry["type"].get_string().value() : std::string_view{};
        if (prediction && type != "H" && type != "L")
            throw std::runtime_error("Invalid NOAA tide event");
        events.push_back({utc_minute(entry["t"].get_string().value()), value, type == "H"});
    }
    if (events.empty() || std::adjacent_find(events.begin(), events.end(),
        [](const TideEvent& a, const TideEvent& b) { return a.minute >= b.minute; }) != events.end())
        throw std::runtime_error("Missing or unordered NOAA water levels");
    return events;
}

inline double tide_height(const std::vector<TideEvent>& events, double minute)
{
    const auto next = std::upper_bound(events.begin(), events.end(), minute,
        [](double t, const TideEvent& event) { return t < event.minute; });
    if (next == events.begin() || next == events.end())
        throw std::runtime_error("NOAA predictions do not bracket the forecast");
    const auto& previous = *(next - 1);
    const double progress = (minute - previous.minute) / (next->minute - previous.minute);
    const double weight = 0.5 * (1.0 - std::cos(3.141592653589793 * progress));
    return std::lerp(previous.metres, next->metres, weight);
}

struct TideEventPair {
    TideEvent downstream;
    TideEvent upstream;
};

inline std::vector<TideEventPair> pair_tide_events(const std::vector<TideEvent>& downstream,
                                                  const std::vector<TideEvent>& upstream)
{
    std::vector<TideEventPair> pairs;
    for (const auto& event : downstream) {
        const TideEvent* match = nullptr;
        double closest = 6 * 60;
        for (const auto& candidate : upstream) {
            const double difference = std::abs(candidate.minute - event.minute);
            if (candidate.high == event.high && difference < closest) {
                match = &candidate;
                closest = difference;
            }
        }
        if (!match)
            continue;
        if (!pairs.empty() && (pairs.back().upstream.minute >= match->minute ||
            pairs.back().downstream.high == event.high))
            throw std::runtime_error("NOAA tide events could not be aligned between gauges");
        pairs.push_back({event, *match});
    }
    return pairs;
}

inline void fill_tide_forecast(TideForecast& forecast,
                               const std::array<std::vector<TideEvent>, tide_gauge_count>& gauges)
{
    std::array<std::vector<TideEventPair>, tide_gauge_count - 1> segments;
    for (int gauge = 0; gauge < tide_gauge_count - 1; ++gauge)
        segments[gauge] = pair_tide_events(gauges[gauge], gauges[gauge + 1]);

    for (int row = 0; row <= tide_steps; ++row) {
        const double minute = forecast.start_minute + row * tide_step_minutes;
        for (int gauge = 0; gauge < tide_gauge_count; ++gauge)
            forecast.frames[row].station_heights[gauge] = static_cast<float>(tide_height(gauges[gauge], minute));
    }

    for (int reach = 0; reach < reach_count; ++reach) {
        const int first = reach_endpoints[reach];
        const int last = reach_endpoints[reach + 1];
        const double start = tide_gauges[first].latitude;
        const double end = tide_gauges[last].latitude;
        for (int sample = 0; sample < tide_profile_samples; ++sample) {
            const double latitude = std::lerp(start, end, double(sample) / (tide_profile_samples - 1));
            int segment = first;
            while (segment + 1 < last && latitude > tide_gauges[segment + 1].latitude)
                ++segment;
            const double from = tide_gauges[segment].latitude;
            const double to = tide_gauges[segment + 1].latitude;
            const double fraction = (latitude - from) / (to - from);

            // Interpolate the time of each turning point as well as its height so
            // the same high tide can travel continuously between the gauges.
            std::vector<TideEvent> local;
            for (const auto& pair : segments[segment]) {
                local.push_back({
                    std::lerp(pair.downstream.minute, pair.upstream.minute, fraction),
                    std::lerp(pair.downstream.metres, pair.upstream.metres, fraction),
                    pair.downstream.high,
                });
            }
            for (int row = 0; row <= tide_steps; ++row) {
                const double minute = forecast.start_minute + row * tide_step_minutes;
                forecast.frames[row].surface[reach][sample] = static_cast<float>(tide_height(local, minute));
            }
        }

        for (int row = 0; row <= tide_steps; ++row) {
            const double minute = forecast.start_minute + row * tide_step_minutes;
            for (int segment = first; segment < last; ++segment) {
                for (const auto& pair : segments[segment]) {
                    const auto [earlier, later] = std::minmax(pair.downstream.minute, pair.upstream.minute);
                    if (!pair.downstream.high || minute < earlier || minute >= later)
                        continue;
                    const double fraction = (minute - pair.downstream.minute) /
                        (pair.upstream.minute - pair.downstream.minute);
                    const double latitude = std::lerp(tide_gauges[segment].latitude,
                                                     tide_gauges[segment + 1].latitude, fraction);
                    forecast.frames[row].crest[reach] = static_cast<float>((latitude - start) / (end - start));
                    forecast.frames[row].crest_segment[reach] = segment;
                }
            }
        }
    }
    forecast.available = true;
}

inline void load_tide_forecast(TideForecast& forecast)
{
    using namespace std::chrono;
    forecast.start_minute = duration<double, std::ratio<60>>(system_clock::now().time_since_epoch()).count();
    char begin[9], end[9];
    format_utc(forecast.start_minute - 1440, "%Y%m%d", begin, sizeof(begin));
    format_utc(forecast.start_minute + 2 * 1440, "%Y%m%d", end, sizeof(end));

    std::array<std::vector<TideEvent>, tide_gauge_count> gauges;
    for (int index = 0; index < tide_gauge_count; ++index) {
        gauges[index] = fetch_tide_series(std::string("product=predictions&interval=hilo&begin_date=")
            + begin + "&end_date=" + end + "&station=" + tide_gauges[index].id, true);
    }
    fill_tide_forecast(forecast, gauges);

    for (int reach = 0; reach < reach_count; ++reach) {
        const int gauge = reach == 0 ? 0 : tide_gauge_count - 1;
        try {
            const auto recent = fetch_tide_series(std::string("product=water_level&date=recent&station=")
                + tide_gauges[gauge].id, false);
            forecast.observations[reach] = recent.back();
        } catch (const std::exception& error) {
            fprintf(stderr, "%s observations unavailable: %s\n", tide_gauges[gauge].name, error.what());
        }
    }
}
}
