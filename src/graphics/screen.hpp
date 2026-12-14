#pragma once
#include "Camera.hpp"
#include "Object.hpp"
#include "../api/api.hpp"
#include "../utils.h"
#include "graphics.hpp"
#include "../language_table.hpp"
#include "../api/tidal_predictions.hpp"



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
	String8  id;
	String16 name;
	String8  model_path;
	String8  text_path;
	u8       is_live;
};

#ifdef WIN32_PLATFORM_ENABLED
	const Station_Tag station_tag_map[STATION_AMOUNT] =
	{
		[STATION_THE_BATTERY] = {
			.id         = STR8_LIT("8518750"),
			.name       = STR16_LIT("The Battery, NY"),
			.model_path = STR8_LIT("assets/TheBattery.obj"),
			.text_path  = STR8_LIT("assets/tbtext.png"),
			.is_live    = true,
		},
		[STATION_SPUYTEN_DUYVIL] = {
			.id         = STR8_LIT("8518903"),
			.name       = STR16_LIT("Spuyten Duyvil, NY"),
			.model_path = STR8_LIT("assets/default.obj"),
			.text_path  = STR8_LIT("assets/defaulttext.png"),
			.is_live    = false,
		},
		[STATION_RIVERDALE_HR] = {
			.id         = STR8_LIT("8518905"),
			.name       = STR16_LIT("Riverdale HR, NY"),
			.model_path = STR8_LIT("assets/rvd.obj"),
			.text_path  = STR8_LIT("assets/defaulttext.png"),
			.is_live    = false,
		},
		[STATION_ALPINE_HR] = {
			.id         = STR8_LIT("8530095"),
			.name       = STR16_LIT("Alpine HR, NY"),
			.model_path = STR8_LIT("assets/default.obj"),
			.text_path  = STR8_LIT("assets/defaulttext.png"),
			.is_live    = false,
		},
		[STATION_BEACON_HR] = {
			.id         = STR8_LIT("8518934"),
			.name       = STR16_LIT("Beacon HR, NY"),
			.model_path = STR8_LIT("assets/beacon.obj"),
			.text_path  = STR8_LIT("assets/defaulttext.png"),
			.is_live    = false,
		},
		[STATION_HYDE_PARK] = {
			.id         = STR8_LIT("8518951"),
			.name       = STR16_LIT("Hyde Park, NY"),
			.model_path = STR8_LIT("assets/default.obj"),
			.text_path  = STR8_LIT("assets/defaulttext.png"),
			.is_live    = false,
		},
		[STATION_TURKEY_POINT_NEERS_HR] = {
			.id         = STR8_LIT("8518962"),
			.name       = STR16_LIT("Turkey Point NEERS, NY"),
			.model_path = STR8_LIT("assets/tp.obj"),
			.text_path  = STR8_LIT("assets/tptext.png"),
			.is_live    = true,
		},
		[STATION_COXSACKIE_HR] = {
			.id         = STR8_LIT("8518979"),
			.name       = STR16_LIT("Coxsackie HR, NY"),
			.model_path = STR8_LIT("assets/default.obj"),
			.text_path  = STR8_LIT("assets/defauttext.png"),
			.is_live    = false,
		}, //NOTE: (Dylan) Can show data for data, but cant show recent??
		[STATION_UNION_CITY_HR] = {
			.id         = STR8_LIT("8530645"),
			.name       = STR16_LIT("Union city, NY"),
			.model_path = STR8_LIT("assets/default.obj"),
			.text_path  = STR8_LIT("assets/defaulttext.png"),
			.is_live    = false,
		},
	};
#else
	const Station_Tag station_tag_map[STATION_AMOUNT] =
	{
		[STATION_THE_BATTERY] = {
			.id         = STR8_LIT("8518750"),
			.name       = STR16_LIT("The Battery, NY"),
			.model_path = STR8_LIT("assets/default.obj"),
			.text_path  = STR8_LIT("assets/tbtext.png"),
			.is_live    = true,
		},
		[STATION_SPUYTEN_DUYVIL] = {
			.id         = STR8_LIT("8518903"),
			.name       = STR16_LIT("Spuyten Duyvil, NY"),
			.model_path = STR8_LIT("assets/default.obj"),
			.text_path  = STR8_LIT("assets/tbtext.png"),
			.is_live    = false,
		},
		[STATION_RIVERDALE_HR] = {
			.id         = STR8_LIT("8518905"),
			.name       = STR16_LIT("Riverdale HR, NY"),
			.model_path = STR8_LIT("assets/default.obj"),
			.text_path  = STR8_LIT("assets/tbtext.png"),
			.is_live    = false,
		},
		[STATION_ALPINE_HR] = {
			.id         = STR8_LIT("8530095"),
			.name       = STR16_LIT("Alpine HR, NY"),
			.model_path = STR8_LIT("assets/default.obj"),
			.text_path  = STR8_LIT("assets/tbtext.png"),
			.is_live    = false,
		},
		[STATION_BEACON_HR] = {
			.id         = STR8_LIT("8518934"),
			.name       = STR16_LIT("Beacon HR, NY"),
			.model_path = STR8_LIT("assets/default.obj"),
			.text_path  = STR8_LIT("assets/tbtext.png"),
			.is_live    = false,
		},
		[STATION_HYDE_PARK] = {
			.id         = STR8_LIT("8518951"),
			.name       = STR16_LIT("Hyde Park, NY"),
			.model_path = STR8_LIT("assets/default.obj"),
			.text_path  = STR8_LIT("assets/tbtext.png"),
			.is_live    = false,
		},
		[STATION_TURKEY_POINT_NEERS_HR] = {
			.id         = STR8_LIT("8518962"),
			.name       = STR16_LIT("Turkey Point NEERS, NY"),
			.model_path = STR8_LIT("assets/default.obj"),
			.text_path  = STR8_LIT("assets/tptext.png"),
			.is_live    = true,
		},
		[STATION_COXSACKIE_HR] = {
			.id         = STR8_LIT("8518979"),
			.name       = STR16_LIT("Coxsackie HR, NY"),
			.model_path = STR8_LIT("assets/default.obj"),
			.text_path  = STR8_LIT("assets/tbtext.png"),
			.is_live    = false,
		}, //NOTE: (Dylan) Can show data for data, but cant show recent??
		[STATION_UNION_CITY_HR] = {
			.id         = STR8_LIT("8530645"),
			.name       = STR16_LIT("Union city, NY"),
			.model_path = STR8_LIT("assets/default.obj"),
			.text_path  = STR8_LIT("assets/tbtext.png"),
			.is_live    = false,
		},
	};
#endif


enum { CONST_COUNT = 5 };

static const StationHarmonic station_harmonics[STATION_AMOUNT][CONST_COUNT] = {
    /* Confirmed baseline from your table */
    [STATION_THE_BATTERY] = {
        { CONST_M2, "M2", 2.201, 28.9841042,  18.2 },
        { CONST_S2, "S2", 0.420, 30.0000000,  42.9 },
        { CONST_N2, "N2", 0.512, 28.4397295,   0.5 },
        { CONST_K1, "K1", 0.338, 15.0410686, 178.0 },
        { CONST_O1, "O1", 0.200, 13.9430356, 176.3 },
    },

    /* Lower/mid-river estimates: M2, S2, N2, K1 from earlier; O1 ~0.6 * K1; epochs shifted ~20-45 deg */
    [STATION_SPUYTEN_DUYVIL] = {
        { CONST_M2, "M2", 1.765, 28.9841042,  40.0 }, /* ESTIMATE epoch */
        { CONST_S2, "S2", 0.341, 30.0000000,  65.0 }, /* ESTIMATE epoch */
        { CONST_N2, "N2", 0.377, 28.4397295,  25.0 }, /* ESTIMATE epoch */
        { CONST_K1, "K1", 0.269, 15.0410686, 195.0 }, /* ESTIMATE epoch */
        { CONST_O1, "O1", 0.160, 13.9430356, 195.0 }, /* ESTIMATE amp & epoch */
    },

    [STATION_RIVERDALE_HR] = {
        { CONST_M2, "M2", 1.795, 28.9841042,  50.0 }, /* ESTIMATE epoch */
        { CONST_S2, "S2", 0.335, 30.0000000,  75.0 }, /* ESTIMATE epoch */
        { CONST_N2, "N2", 0.400, 28.4397295,  35.0 }, /* ESTIMATE epoch */
        { CONST_K1, "K1", 0.266, 15.0410686, 200.0 }, /* ESTIMATE epoch */
        { CONST_O1, "O1", 0.160, 13.9430356, 200.0 }, /* ESTIMATE amp & epoch */
    },

    [STATION_ALPINE_HR] = {
        { CONST_M2, "M2", 1.700, 28.9841042,  65.0 }, /* ESTIMATE amp & epoch */
        { CONST_S2, "S2", 0.310, 30.0000000,  90.0 }, /* ESTIMATE amp & epoch */
        { CONST_N2, "N2", 0.370, 28.4397295,  50.0 }, /* ESTIMATE amp & epoch */
        { CONST_K1, "K1", 0.270, 15.0410686, 205.0 }, /* ESTIMATE amp & epoch */
        { CONST_O1, "O1", 0.160, 13.9430356, 205.0 }, /* ESTIMATE amp & epoch */
    },

    /* Beacon: M2 & S2 amp/epoch from earlier; remaining amps/epochs estimated */
    [STATION_BEACON_HR] = {
        { CONST_M2, "M2", 1.509, 28.9841042, 339.8 },
        { CONST_S2, "S2", 0.243, 30.0000000, 358.3 },
        { CONST_N2, "N2", 0.320, 28.4397295, 320.0 }, /* ESTIMATE amp & epoch */
        { CONST_K1, "K1", 0.320, 15.0410686, 230.0 }, /* ESTIMATE amp & epoch */
        { CONST_O1, "O1", 0.190, 13.9430356, 230.0 }, /* ESTIMATE amp & epoch */
    },

    /* Hyde Park: M2, S2, N2, K1 amps from earlier; O1 & epochs estimated */
    [STATION_HYDE_PARK] = {
        { CONST_M2, "M2", 1.650, 28.9841042, 355.0 }, /* ESTIMATE epoch */
        { CONST_S2, "S2", 0.253, 30.0000000,  15.0 }, /* ESTIMATE epoch */
        { CONST_N2, "N2", 0.325, 28.4397295, 340.0 }, /* ESTIMATE epoch */
        { CONST_K1, "K1", 0.410, 15.0410686, 245.0 }, /* ESTIMATE epoch */
        { CONST_O1, "O1", 0.220, 13.9430356, 245.0 }, /* ESTIMATE amp & epoch */
    },

    /* Turkey Point: M2, S2, N2, K1 amps from earlier; O1 & epochs estimated */
    [STATION_TURKEY_POINT_NEERS_HR] = {
        { CONST_M2, "M2", 1.785, 28.9841042,  25.0 }, /* ESTIMATE epoch */
        { CONST_S2, "S2", 0.289, 30.0000000,  45.0 }, /* ESTIMATE epoch */
        { CONST_N2, "N2", 0.367, 28.4397295,  10.0 }, /* ESTIMATE epoch */
        { CONST_K1, "K1", 0.381, 15.0410686, 260.0 }, /* ESTIMATE epoch */
        { CONST_O1, "O1", 0.210, 13.9430356, 260.0 }, /* ESTIMATE amp & epoch */
    },

    /* Upper river estimate: attenuated semidiurnal range, progressive phase lag */
    [STATION_COXSACKIE_HR] = {
        { CONST_M2, "M2", 1.450, 28.9841042,  75.0 }, /* ESTIMATE amp & epoch */
        { CONST_S2, "S2", 0.220, 30.0000000,  95.0 }, /* ESTIMATE amp & epoch */
        { CONST_N2, "N2", 0.280, 28.4397295,  60.0 }, /* ESTIMATE amp & epoch */
        { CONST_K1, "K1", 0.350, 15.0410686, 280.0 }, /* ESTIMATE amp & epoch */
        { CONST_O1, "O1", 0.190, 13.9430356, 280.0 }, /* ESTIMATE amp & epoch */
    },

    /* Union City estimate: closer to lower harbor */
    [STATION_UNION_CITY_HR] = {
        { CONST_M2, "M2", 1.850, 28.9841042,  30.0 }, /* ESTIMATE amp & epoch */
        { CONST_S2, "S2", 0.350, 30.0000000,  55.0 }, /* ESTIMATE amp & epoch */
        { CONST_N2, "N2", 0.410, 28.4397295,  15.0 }, /* ESTIMATE amp & epoch */
        { CONST_K1, "K1", 0.280, 15.0410686, 190.0 }, /* ESTIMATE amp & epoch */
        { CONST_O1, "O1", 0.165, 13.9430356, 190.0 }, /* ESTIMATE amp & epoch */
    },
};

enum Screen_Status_Flags
{
	SCREEN_NIL				= 0,
	SCREEN_ACTIVE			= 1 << 1,
	SCREEN_RESIZED			= 1 << 2,
	SCREEN_MOVED			= 1 << 3,
	SCREEN_SELECTED			= 1 << 4,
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
	Object model_object;
	Object text_object;
	Vertex_Container water_verts;
	Station station;
	Timestamp_Manager timestamp_manager;
	Orbit_Camera camera;
	Station_Tag tag;
	Vec4f screen_dimensions;
	Vec3f model_center;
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
	u32 water_vao;
	u32 water_vbo;
	f32 water_floor_y, water_ceil_y;   // pixel space, top-down
	f32 water_min_tide, water_max_tide; // meters
	f32 water_surface_low_y;   // surface y at min tide (px, top-down)
	f32 water_surface_high_y;  // surface y at max tide
	f32 display_tide;          // smoothed tide in meters
	Language_Text_Manager* text_manager;
	bool is_3d;

	 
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
	u32 last_left_idx;
	u32 last_right_idx;
	u32 capacity;
	u32 initial_capacity;
	u32 active_count;
	bool is_live;
};



void screen_manager_init(Screen_Manager* manager, Language_Text_Manager* text_manager, float window_width, float window_height, mat4* projection3d, mat4* projection2d, bool is_live);
void screen_manager_set_live(Screen_Manager* manager, bool live);
void screen_manager_update(Screen_Manager* manager, u64 current_water_level_idx, float dt);
void screen_manager_render(Screen_Manager* manager, Graphics* graphics, float current_width, float current_height);
void screen_change_left_selected(Screen_Manager* manager, u32 idx);
void screen_change_right_selected(Screen_Manager* manager, u32 idx);



