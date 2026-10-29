#pragma once
#include "../utils.h"
#include "Object.hpp"
#include "graphics.hpp"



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



#define UI_COLOR_BACKGROUND (Color){0.864, 0.953. 1.0, 1.0}
#define UI_COLOR_PANEL UI_COLOR_WHITE
#define UI_BORDER_COLOR_PANEL (Color){0.749, 0.878, 0.969, 1.0}

enum Ui_Type
{
	UI_NIL = 0,
	UI_PANEL,
	UI_CONTAINER,
	UI_BUTTON,
	UI_SLIDER,
	UI_TOGGLE,
	UI_LIST,
	UI_BORDER,
	UI_TEXT,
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
	UI_SLIDER_SLIDING_FLAG			= (1 << 14)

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
	u16 button_flags;
};


struct Ui_Slider
{
//	Vec4f button_rect[2];
//	Color button_color[2]; //Inner and outer color
	Vec4f slide_rect[2];
	Color slide_color[2];
	u16 slider_flags;
//	Vertex vertex[4];
};

struct Ui_Panel
{

	Vec4f rect[2]; //Inner and border data
	Color color[2]; 
	const char* panel_name;
	u32 panel_flags;
};


struct Ui_Text
{

	Color color;
	Vec2f pos;
	const char* text;
	f32 scale;
};



#define MAX_ROW_COL_COUNT 10

#define MAX_ELEMENTS_ROW 64
#define MAX_ELEMENTS_COL 64

#define MAX_ELEMENTS (MAX_ELEMENTS_ROW + MAX_ELEMENTS_COL)




struct Ui_Element
{

	Ui_Type type;
	Ui_Alignment alignment;
	union{
		
		Ui_Panel panel;
		Ui_Slider slider;
		Ui_Panel button;
		Ui_Text text;
	};
	s32 parent_idx;
	s32 child_idx;
	s32 next_sibling_idx;

};




struct Ui_States
{

	//s32 state_idx[MAX_ELEMENTS];
	char name[MAX_ELEMENTS][64];
	u16 state_flags[MAX_ELEMENTS];
	Vec4f saved_rect[MAX_ELEMENTS];
	u32 state_count;

};


struct Ui_State_View
{
	u16* state_flags;
	Vec4f* saved_rect;

};



struct Ui_Event
{
	Ui_States state;
	Vec2f mouse_pos;
	s32 selected_ui_element;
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
#define MAX_VERTICES (MAX_ELEMENTS * 4)



struct Ui_Manager
{
	Ui_Element elements[MAX_ELEMENTS];
//	Ui_Element free_elements[MAX_ELEMENTS];
	Vertex vertex_buffer[MAX_VERTICES];
	Ui_Text text[MAX_ELEMENTS];
	s32 parent_stack[MAX_ELEMENTS];
	Font_Renderer text_renderer;
	Graphics graphics;
	Ui_Event events;
	Row_Data row_data;
	u32 row_count;
	u32 vertex_count;
	u32 panel_count;
	u32 text_count;
	u32 element_count;
	u32 events_to_track;
	u32 element_capacity;
	u32 last_active;
	u32 current_panel_idx;
	u32* window_width;
	u32* window_height;
	Ui_Alignment row_alignment;


};




extern Ui_Manager ui_manager;

void ui_manager_init(u32* window_width, u32* window_height);
void ui_init_panel(const char* name,  Vec2f position, Vec2f size, float border_thickness = 10.0f, Color color = UI_COLOR_GRAY, u32 flags = UI_PANEL_STATIC_FLAG, Color border_color = UI_COLOR_GRAY);
void ui_panel_end();

void ui_events(Platform* platform);
void ui_row_set(Ui_Alignment alignment, Vec2f position, float height, float margin);
void ui_row_end();
void ui_row_set_item_margin(float item_margin);
bool ui_push_button(const char* tag, Vec2f position, Vec2f size, Color inner_color);
void ui_button_end();
s64 ui_push_slider(const char* tag, Vec2f position, Vec2f size, Color color, Vec2i ranges, u32 flags = UI_SLIDER_AT_START_FLAG);
void ui_slider_end();
void ui_push_text(const char* text, Vec2f position, f32 scale, Color color);
void ui_text_end();
void ui_render();
void ui_flush();


