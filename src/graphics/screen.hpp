#pragma once
#include "Object.hpp"
#include "../api/tide_forecast.hpp"
#include "../utils.h"
#include "graphics.hpp"




enum Station_Type
{
	STATION_THE_BATTERY = 0,
	STATION_SPUYTEN_DUYVIL,
	STATION_RIVERDALE_HR,
	STATION_ALPINE_HR,
	STATION_BEACON_HR,
	STATION_HYDE_PARK,
	STATION_TURKEY_POINT_NEERS_HR,
	STATION_COXSACKIE_HR,
	STATION_UNION_CITY_HR,
	STATION_AMOUNT

};


//FIX: Refactor struct so its properly aligned which would mean fixing the way we are setting up the station_tag_map

struct Station_Tag
{
	String8 id;
	String16 name;
	String8 model_path;
	u8 is_live;

};



//NOTE: (Dylan) I am aware, I can use a hash-map, however that is overkill
const Station_Tag station_tag_map[STATION_AMOUNT]  = 
{ 
	[STATION_THE_BATTERY] = {STR8_LIT("8518750"), STR16_LIT("The Battery, NY"), STR8_LIT("assets/low-polytestterrain.obj"), true},
	[STATION_SPUYTEN_DUYVIL] = {STR8_LIT("8518903"), STR16_LIT("Spuyten Duyvil, NY"), STR8_LIT("assets/low-polytestterrain.obj"), false},
	[STATION_RIVERDALE_HR] = {STR8_LIT("8518905"), STR16_LIT("Riverdale Hudson River, NY"), STR8_LIT("assets/low-polytestterrain.obj"), false},
	[STATION_ALPINE_HR] = {STR8_LIT("8530095"), STR16_LIT("Alpine Hudson River, NY"), STR8_LIT("assets/low-polytestterrain.obj"), false},
	[STATION_BEACON_HR] = {STR8_LIT("8518934"), STR16_LIT("Beacon Hudson River, NY"), STR8_LIT("assets/low-polytestterrain.obj"), false},
	[STATION_HYDE_PARK] = {STR8_LIT("8518951"), STR16_LIT("Hyde Park, NY"), STR8_LIT("assets/low-polytestterrain.obj"), false},
	[STATION_TURKEY_POINT_NEERS_HR] = {STR8_LIT("8518962"), STR16_LIT("Turkey Point NEERS Hudson River, NY"), STR8_LIT("assets/low-polytestterrain.obj"), true},
	[STATION_COXSACKIE_HR] = {STR8_LIT("8518979"), STR16_LIT("Coxsackie Hudson River, NY"), STR8_LIT("assets/low-polytestterrain.obj"), false}, //NOTE: (Dylan) Can show data for data, but cant show recent??
	[STATION_UNION_CITY_HR] = {STR8_LIT("8530645"), STR16_LIT("Union city, NY"), STR8_LIT("assets/low-polytestterrain.obj"), false},
};



enum Screen_Status_Flags
{
	SCREEN_NIL				= 0,
	SCREEN_ACTIVE			= 1 << 1,
	SCREEN_RESIZED			= 1 << 2,
	SCREEN_MOVED			= 1 << 3,
	SCREEN_SELECTED			= 1 << 4
};



struct Screen
{
	Object object;
	Station_Tag tag;
	Vec4f screen_dimensions;
	float current_window_width, current_window_height;
	u32 screen_id;
	u32 screen_flag;

	 
};


#define MAX_SCREENS 50
#define INITIAL_CAPACITY STATION_AMOUNT


void screen_obj_init(Screen* screen);

enum Screen_Manger_Flags {  };

struct Screen_Manager
{
	Screen screens[MAX_SCREENS];
	Screen next_screen;
	Screen last_last;
	noaa::TideForecast forecast;
	int selected_step;
	u32 current_selected;
	u32 capacity;
};



void screen_manager_init(Arena* arena, Screen_Manager* manager, float window_width, float window_height);

void screen_manager_update(Screen_Manager* manager, u64 current_water_level_idx, float dt);

void screen_manager_render(Screen_Manager* manager, Graphics* graphics, float current_width, float current_height);

