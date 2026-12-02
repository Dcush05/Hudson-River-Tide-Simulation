#pragma once
#include "../utils.h"
#include "Object.hpp"
#include "graphics.hpp"
#include "screen.hpp"
#define _USE_MATH_DEFINES 
#ifdef WIN32_PLATFORM_ENABLED
	#include <corecrt_math_defines.h>
#endif
#include <math.h>


#define UI_COLOR_BLACK			 (Color){ 0.0,  0.0,  0.0,  1.0 }
#define UI_COLOR_DARK_GRAY		 (Color){ 0.2,  0.2,  0.2,  1.0 }
#define UI_COLOR_GRAY			 (Color){ 0.5,  0.5,  0.5,  1.0 }
#define UI_COLOR_LIGHT_GRAY		 (Color){ 0.8,  0.8,  0.8,  1.0 }
#define UI_COLOR_WHITE			 (Color){ 1.0,  1.0,  1.0,  1.0 }


#define UI_COLOR_RED			 (Color){ 1.0,  0.0,  0.0,  1.0 }
#define UI_COLOR_LIGHT_RED		 (Color){ 1.0,  0.4,  0.4,  1.0 }
#define UI_COLOR_DARK_RED		 (Color){ 0.6,  0.0,  0.0,  1.0 }


#define UI_COLOR_GREEN			 (Color){ 0.0,  1.0,  0.0,  1.0 }
#define UI_COLOR_LIGHT_GREEN	 (Color){ 0.4,  1.0,  0.4,  1.0 }
#define UI_COLOR_DARK_GREEN		 (Color){ 0.0,  0.6,  0.0,  1.0 }


#define UI_COLOR_BLUE			 (Color){ 0.0,  0.0,  1.0,  1.0 }
#define UI_COLOR_LIGHT_BLUE      (Color){ 0.4,  0.7,  1.0,  1.0 }
#define UI_COLOR_DARK_BLUE       (Color){ 0.0,  0.0,  0.6,  1.0 }



#define UI_COLOR_BACKGROUND (Color){0.864, 0.953, 1.0, 1.0}
#define UI_COLOR_PANEL UI_COLOR_WHITE
#define UI_BORDER_COLOR_PANEL (Color){0.749, 0.878, 0.969, 1.0}
#define	UI_COLOR_MAIN_TEXT (Color){0.071f, 0.196f, 0.290f, 1.0}

#define UI_COLOR_RECT_HIGHLIGHT_TIMESTAMP (Color){1.0, 0.870f, 0.0, 0.25}
#define UI_COLOR_TEXT_HIGHLIGHT_TIMESTAMP (Color){0.420, 0.275, 0.0, 0.75}


#define UI_COLOR_PLAY_BUTTON (Color){0.1137f, 0.4353f, 0.6471f, 1.0f}
#define UI_COLOR_PLAY_BUTTON_SHADOW (Color){ 0.070588f, 0.305882f, 0.470588f, 1.0f }


#define UI_COLOR_SUB_TEXT (Color){0.3098f, 0.4196f, 0.5020f, 1.0f}
#define UI_COLOR_CHANGE_TEXT (Color){0.1137f, 0.4353f, 0.6471f, 1.0f}





#define UI_COLOR_LOWEST_TIDE  (Color){0.955f, 0.905f, 0.750f, 1.0f}
#define UI_COLOR_HIGHEST_TIDE (Color){0.840f, 0.900f, 0.955f, 1.0f}


#define UI_COLOR_DIFFERENT_DAY_BUTTON (Color){0.835f, 0.439f, 0.145f, 1.0f}

#define UI_COLOR_DIFFERENT_DAY_BUTTON_SHADOW (Color){0.659f, 0.325f, 0.082f, 1.0f}
#define UI_COLOR_CHANGE_BUTTON        (Color){0.827f, 0.957f, 0.949f, 1.0f} // #D3F4F2
#define UI_COLOR_RIVER_TEAL        (Color){0.059f, 0.478f, 0.522f, 1.0f} // #0F7A85


#define UI_ICON_PLAY_RECT (Vec4f){128, 0, 64, 64}
#define UI_ICON_PAUSE_RECT (Vec4f){192, 0, 64, 64}
#define UI_ICON_FORWARD_RECT (Vec4f){64, 0, 64, 64}
#define UI_ICON_BACKWARD_RECT (Vec4f){0, 0, 64, 64}
#define UI_ICON_CALENDAR_RECT (Vec4f){0, 64, 64, 64}
#define UI_ICON_DOT_RECT (Vec4f){64,64,64,64}


#define MAX_LIST_ITEMS STATION_AMOUNT
enum Ui_Type
{
	UI_NIL = 0,
	UI_PANEL,
	UI_CONTAINER,
	UI_BUTTON,
	UI_SLIDER,
	UI_TOGGLE,
	UI_BORDER,
	UI_TEXT,
	UI_ICON, 
};




enum Ui_Flags
{
	
	UI_NIL_FLAG						= (1 << 0),
	UI_HOVER_FLAG					= (1 << 1),
	UI_PRESSED_FLAG					= (1 << 2),
	UI_RELEASED_FLAG				= (1 << 3),
	UI_PARENT_FLAG					= (1 << 4),
	UI_SIBLING_FLAG					= (1 << 5),
	UI_CHILD_FLAG					= (1 << 6),
	UI_PANEL_STATIC_FLAG			= (1 << 7),
	UI_PANEL_SET_BORDER_FLAG		= (1 << 8),
	UI_PANEL_MOVABLE_FLAG			= (1 << 9),
	UI_PANEL_OPENGL_SURFACE_FLAG	= (1 << 10),
	UI_SLIDER_AT_START_FLAG			= (1 << 11),
	UI_SLIDER_AT_MIDDLE_FLAG		= (1 << 12),
	UI_SLIDER_AT_END_FLAG			= (1 << 13),
	UI_SLIDER_SLIDING_FLAG			= (1 << 14),
	UI_SLIDER_BOTTOM_SUBTEXT_FLAG	= (1 << 15),
	UI_TEXT_INCLUDE_RECT_FLAG		= (1 << 16),
	UI_TEXT_RENDER_BOLD_FLAG		= (1 << 17),
	UI_BUTTON_BORDER_SHADOWED_FLAG	= (1 << 18),
	UI_BUTTON_LABLED_FLAG			= (1 << 19),
	UI_TOGGLE_LABLED_FLAG			= (1 << 20),
	UI_TOGGLE_SWITCHED_ON_FLAG		= (1 << 21),
	UI_TOGGLE_SWITCHED_OFF_FLAG		= (1 << 22),
	UI_CONTAINER_POPUP_FLAG			= (1 << 23)

};




enum Ui_Alignment
{
	UI_ALIGNMENT_NIL = 0,
	UI_ALIGNMENT_AUTO,
	UI_ALIGNMENT_RIGHT,
	UI_ALIGNMENT_CENTER,
	UI_ALIGNMENT_LEFT,
};


struct Ui_Button
{
	Vec4f rect[2]; //Inner and outer rect
	Color color[2]; //Inner and outer color
	u32 button_flags;
};


struct Ui_Slider
{
//	Vec4f button_rect[2];
//	Color button_color[2]; //Inner and outer color
	Vec4f slide_rect[2];
	Color slide_color[2];
	u32 sub_text_count;
	u32 slider_flags;
//	Vertex vertex[4];
};

struct Ui_Panel
{

	Vec4f rect[2]; //Inner and border data
	Color color[2]; 
	const char* panel_name;
	float panel_thickness;
	u32 panel_flags;
};


struct Ui_Container
{

	Vec4f rect[2]; //Inner and border data
	Color color[2]; 
	const char* container_name;
	u32 container_flags;
};


struct Ui_Toggle
{
	String16 labels[2];
	Vec4f rect[2]; //Inner rect (The handle rect that shifts position based on toggle), outer rect/track (where the hadle rect is going to slide against)
	Color color[2];
	const char* toggle_name;
	u32 toggle_flags;
	
};

struct Ui_Text
{
	Vec4f text_rect;
	Color text_rect_color;
	Color color;
	Vec2f pos;
	const char* text;
	f32 scale;
	u32 text_flags;

};


struct Ui_Icon
{
	Vec4f rect;
	Vec4f texture_rect;
	Vec2f position;
	Texture texture;

};


struct Ui_List
{
	String16 items[MAX_LIST_ITEMS];
	u64 is_live_stations[MAX_LIST_ITEMS];
	Vec2f position;
	Vec2f size;
	u16 item_count;
	
};

#define MAX_ROW_COL_COUNT 10

#define MAX_ELEMENTS_ROW 80
#define MAX_ELEMENTS_COL 80

#define MAX_ELEMENTS (MAX_ELEMENTS_ROW + MAX_ELEMENTS_COL)




struct Ui_Element
{

	union{
		
		Ui_Toggle toggle;
		Ui_Panel panel;
		Ui_Container container;
		Ui_Slider slider;
		Ui_Button button;
		Ui_Text text;
		Ui_Icon icon;
		Ui_List list;
	};

	Ui_Alignment alignment;
	Ui_Type type;
	s32 parent_idx;
	s32 child_idx;
	s32 next_sibling_idx;

};




struct Ui_States
{

	//s32 state_idx[MAX_ELEMENTS];
	char name[MAX_ELEMENTS][64];
	u32 state_flags[MAX_ELEMENTS];
	Vec4f saved_rect[MAX_ELEMENTS];
	u64 event_id[MAX_ELEMENTS];
	u32 state_count;

};


struct Ui_State_View
{
	Vec4f* saved_rect;
	u32* state_flags;
	u64* event_id;

};



struct Ui_Event
{
	Ui_States state;
	Vec2f mouse_pos;
	s32 selected_ui_element;
	s32 mouse_wheel_delta;
	float* delta_time;
	float knob_current_travel_time;
	bool mouse_click;

};

struct Row_Data
{
	Vec2f position;
	Vec2f size;
	float margin = 0.0f;
	float current_row_item_margin = 0.0f;
	u32 item_count;
	Ui_Alignment row_alignment;
};
#define MAX_VERTICES (MAX_ELEMENTS * 6)



struct Ui_Manager
{
	Ui_Element elements[MAX_ELEMENTS];
//	Ui_Element free_elements[MAX_ELEMENTS];
	Ui_Icon icon_buffer[MAX_ELEMENTS];
	Vertex vertex_buffer[MAX_VERTICES];
	Vertex icon_vertex_buffer[MAX_VERTICES];
	Ui_Text text[MAX_ELEMENTS];
	s32 parent_stack[MAX_ELEMENTS];
	Font_Renderer text_renderer;
	Font_Renderer bold_text_renderer;
	Graphics graphics;
	Ui_Event events;
	Texture active_icon;
	Row_Data row_data;
	u32 row_count;
	u32 vertex_count;
	u32 icon_vertex_count;
	u32 icon_count;
	u32 panel_count;
	u32 text_count;
	u32 element_count;
	u32 events_to_track;
	u32 element_capacity;
	u32 last_active;
	u32 current_panel_idx;
	u32* window_width;
	u32* window_height;
	bool* active_popup;
	Ui_Alignment row_alignment;



};




extern Ui_Manager ui_manager;
Internal s32 is_popup_active()
{
	return ui_manager.active_popup != NULL;
}


//NOTE: (Dylan) This is a true smooth lerp solution, this is framerate independent meaning that it will look the same no matter the difference in time between frames
//This solution is better than the naive approach
//Credited to gingerBills talk on tools of the trade

Internal float my_lerp(float a, float b, float t, float speed)
{

	//NOTE: M_E is eulers number
	return (b - a) * ( 1 - pow(M_E, (-speed * t)));
}

static inline float smooth_toward(float current, float target, float rate, float dt)
{
    return current + (target - current) * (1.0f - expf(-rate * dt));
}

void ui_manager_init(u32* window_width, u32* window_height, float* delta_time);
void ui_init_panel(const char* name,  Vec2f position, Vec2f size, float border_thickness = 10.0f, Color color = UI_COLOR_GRAY, u32 flags = UI_PANEL_STATIC_FLAG, Color border_color = UI_COLOR_GRAY);
void ui_panel_end();

void ui_events(Platform* platform);
void ui_row_set(Ui_Alignment alignment, Vec2f position, float height, float margin);
void ui_row_end();

void ui_row_set_item_margin(float item_margin);

bool ui_push_button(const char* tag, Vec2f position, Vec2f size, Color inner_color, Color outer_color, u32 flags, float border_thickness = 0.0f);
void ui_button_end();

s64 ui_push_slider(const char* tag, Vec2f position, Vec2f size, Color color, Vec2i ranges, bool auto_play, s64* new_val,u32 flags = UI_SLIDER_AT_START_FLAG, float slider_speed = 0.0003f);
void ui_slider_end();

void ui_push_text(const char* text, Vec2f position, f32 scale, Color color, u32 flags = UI_NIL_FLAG, float width = 0, float height = 0, Vec2f text_padding = {0}, Color rect_color = UI_COLOR_GRAY);
void ui_text_end();



void ui_push_toggle(const char* tag, Vec2f position, Vec2f size, Color inner_color, Color outer_color, bool* state,  u32 flags, float border_thickness, const String16 labels[2], Color text_colors[2]);
void ui_toggle_end();

void ui_container_init(const char* name, Vec2f position, Vec2f size, Color color, Color border_color, float border_thickness, u32 flags);
void ui_container_end();


void ui_push_icon(Texture* texture, Vec4f texture_rect, Vec2f postion, float scale, u32 flags, Color color = UI_COLOR_WHITE);
void ui_icon_end();



Ui_List create_list();
void ui_push_popup_container(const char* tag, Ui_List list, Vec2f position, Vec2f size, float spacing, float scale, u16 visible_rows, bool* is_active, s32* val, Color button_color);

void ui_render();
void ui_flush();


