#include "api/api.hpp"
#include <iostream>

#define CHECK(test) do { if (!(test)) throw std::runtime_error(#test); } while (0)
#ifdef NOAA_LIVE
#include "platform/noaa_win32.hpp"
#else
static std::string response, url;
static Network_Request_Status status = NETWORK_OK;
Network_Request_Status make_network_request(String8* request, std::string* output) {
    url.assign((char*)request->string_data, request->size);
    *output = response;
    return status;
}
#endif

int main() {
    Arena arena = arena_alloc(16 * 1024 * 1024);
    try {
#ifdef NOAA_LIVE
        auto live = noaa::get_water_levels(&arena);
        CHECK(live.type == STATION_INITIALIZED_FROM_REQUEST && live.water_levels.count);
        std::cout << live.name.string_data << " observations: " << live.water_levels.count << '\n';
#else
        for (auto id : {"", "851875", "85187500", "851875x"}) {
            try { (void)noaa::get_water_levels(&arena, id); CHECK(false); }
            catch (const std::invalid_argument&) {}
        }
        try { (void)noaa::get_water_levels(&arena, "8518750", "2026&101"); CHECK(false); }
        catch (const std::invalid_argument&) {}
        CHECK(url.empty());
        const std::string prefix = R"({"metadata":{"id":"8518750","name":"The Battery","lat":"40.7","lon":"-74.01"},"data":[)";
        auto row = [](std::string v) {
            return R"({"t":"2026-10-06 00:00","v":")" + v + R"(","q":"p","f":"0,0,0,0"})";
        };
        response = prefix + row("-0.25") + "," + row("0") + "," + row("") + "]}";
        auto station = noaa::get_water_levels(&arena, std::string_view("8518750x",7), std::string_view("todayx",5));
        CHECK(url.find("date=today&station=8518750&product=water_level&datum=MLLW&time_zone=lst_ldt&units=metric") != std::string::npos);
        CHECK(station.water_levels.count == 2 && station.water_levels.levels[0].value == -0.25);
        CHECK(station.water_levels.levels[1].value == 0 && station.longitude == -74.01);
        response.replace(response.find("8518750"),7,"8518751");
        CHECK(noaa::get_water_levels(&arena).type == STATION_NOT_INITIALIZED);
        for (const std::string v : {"", "NaN", "inf", "1.2x", "1e999"}) {
            response = prefix + row(v) + "]}";
            CHECK(noaa::get_water_levels(&arena).type == STATION_NOT_INITIALIZED);
        }
        for (const auto bad : {"{", R"({"error":{"message":"No data"}})", "{}"}) {
            response = bad;
            CHECK(noaa::get_water_levels(&arena).type == STATION_NOT_INITIALIZED);
        }
        response = prefix + "]}";
        CHECK(noaa::get_water_levels(&arena).type == STATION_NOT_INITIALIZED);
        response = prefix;
        for (int i=0; i<MAX_WATER_LEVEL_COUNT; ++i) response += row("1") + ",";
        response += row("2") + "]}";
        CHECK(noaa::get_water_levels(&arena).water_levels.count == MAX_WATER_LEVEL_COUNT);
        CHECK(!strcmp((char*)station.name.string_data,"The Battery"));
        CHECK(!strcmp((char*)station.water_levels.levels[0].quality.string_data,"p"));
        status = NETWORK_BAD;
        CHECK(noaa::get_water_levels(&arena).type == STATION_NOT_INITIALIZED);
        std::string buffer(16*1024*1024-1,'x');
        char byte = 'x';
        CHECK(noaa::write_callback(&byte,1,1,&buffer)==1);
        CHECK(noaa::write_callback(&byte,1,1,&buffer)==0);
        CHECK(noaa::write_callback(&byte,2,SIZE_MAX,&buffer)==0);
        std::cout << "NOAA offline checks passed\n";
#endif
    } catch (const std::exception& error) {
        std::cerr << "Failed: " << error.what() << '\n';
        return 1;
    }
    arena_free(&arena);
}
