#pragma once
#include "Camera.hpp"
#include "Object.hpp"
#include "../api/api.hpp"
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
	[STATION_THE_BATTERY] = {STR8_LIT("8518750"), STR16_LIT("The Battery, NY"), STR8_LIT("assets/TheBattery.obj"), true},
	[STATION_SPUYTEN_DUYVIL] = {STR8_LIT("8518903"), STR16_LIT("Spuyten Duyvil, NY"), STR8_LIT("assets/TheBattery.obj"), false},
	[STATION_RIVERDALE_HR] = {STR8_LIT("8518905"), STR16_LIT("Riverdale Hudson River, NY"), STR8_LIT("assets/low-polytestterrain.obj"), false},
	[STATION_ALPINE_HR] = {STR8_LIT("8530095"), STR16_LIT("Alpine Hudson River, NY"), STR8_LIT("assets/low-polytestterrain.obj"), false},
	[STATION_BEACON_HR] = {STR8_LIT("8518934"), STR16_LIT("Beacon Hudson River, NY"), STR8_LIT("assets/low-polytestterrain.obj"), false},
	[STATION_HYDE_PARK] = {STR8_LIT("8518951"), STR16_LIT("Hyde Park, NY"), STR8_LIT("assets/low-polytestterrain.obj"), false},
	[STATION_TURKEY_POINT_NEERS_HR] = {STR8_LIT("8518962"), STR16_LIT("Turkey Point NEERS, NY"), STR8_LIT("assets/TheBattery.obj"), true},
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



#define MAX_TIMESTAMP_STR_COUNT 5

typedef struct
{
	String16 timestamp_str[MAX_TIMESTAMP_STR_COUNT];
	u16 count;
}Timestamp_Manager;



enum Screen_Pos
{
	SCREEN_NIL_POS = 0,
	SCREEN_LEFT_POS,
	SCREEN_RIGHT_POS
};



struct Screen
{
	Object object;
	Station station;
	Timestamp_Manager timestamp_manager;
	Orbit_Camera camera;
	Station_Tag tag;
	Vec4f screen_dimensions;
	Vec2f pos;
	double initial_height;
	double current_height;
	double last_height;
	u64 limit_water_levels;
	s32 current_water_level_idx;
	s32 last_water_level_idx;
	Screen_Pos screen_pos;
	u32 screen_id;
	u32 screen_flag;

	 
};


#define MAX_SCREENS 50
#define INITIAL_CAPACITY STATION_AMOUNT


void screen_update(Screen* screen, u64 current_water_level_idx, float dt);
void screen_obj_init(Screen* screen);
void screen_decrement_time(Screen* screen, int multiplier);
void screen_increment_time(Screen* screen, int multiplier);
void screen_set_flag(u32 flag);
void screen_render(Screen* screen, Graphics* graphics);

enum Screen_Manger_Flags {  };

struct Screen_Manager
{
	Screen left_screens[MAX_SCREENS];
	Screen right_screens[MAX_SCREENS];
	Screen next_screen;
	Screen last_last;
	Arena arena;
	Vec2f window_size;
	Vec2f panel_size;
	Vec2f right_panel_pos;
	Vec2f left_panel_pos;
	u64 max_water_level_count;
	u32 current_selected;
	u32 left_idx;
	u32 right_idx;
	u32 capacity;
	u32 initial_capacity;
	u32 active_count;
	bool is_live;
};


void screen_manager_init(Screen_Manager* manager, float window_width, float window_height, mat4* projection, bool is_live);
void screen_manager_set_live(Screen_Manager* manager, bool live);
void screen_manager_update(Screen_Manager* manager, u64 current_water_level_idx, float dt);
void screen_manager_render(Screen_Manager* manager, Graphics* graphics, float current_width, float current_height);
void screen_change_left_selected(Screen_Manager* manager, u32 idx);
void screen_change_right_selected(Screen_Manager* manager, u32 idx);



