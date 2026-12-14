#include "Ui.hpp"
#include "Graphics.hpp"
#include "Object.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../platform/platform.h"
#include "graphics.hpp"
#include "screen.hpp"


#define NOT_CIRCLE_FLAG (1 << 0)
#define IS_CIRCLE_FLAG  (1 << 1)

Ui_Manager ui_manager{};

void ui_manager_init(u32* window_width, u32* window_height, float* delta_time)
{

//	ui_manager = (Ui_Manager){};
	printf("Size of element is: %zu\n", sizeof(Ui_Element));
	
	ui_manager.element_count = 0;	
	ui_manager.panel_count = 0;
	ui_manager.row_count = 0;
	ui_manager.current_panel_idx = 0;
	ui_manager.active_popup = NULL;
	ui_manager.element_capacity = MAX_ELEMENTS;
	memset(ui_manager.parent_stack, -1, sizeof(s32) * MAX_ELEMENTS);
	memset(ui_manager.elements, 0, sizeof(Ui_Element) * MAX_ELEMENTS);

	ui_manager.window_width = window_width;
	ui_manager.window_height = window_height;
	ui_manager.events.delta_time = delta_time; 
	ui_manager.icon_vertex_count = 0;
	ui_manager.events.knob_current_travel_time = 0.0f; 
	ui_manager.active_icon = texture_init("assets/icons.png", TEXTURE_2D);

//	ui_manager.events.selected_ui_element = -1;
	graphics_init(&ui_manager.graphics, *window_width, *window_height);
	ui_manager.text_renderer = font_renderer_init((char*)"assets/baloo2.ttf", 20, &ui_manager.graphics.projection2d);
	ui_manager.bold_text_renderer = font_renderer_init((char*)"assets/baloo2_bold.ttf", 20, &ui_manager.graphics.projection2d);
	if(ui_manager.bold_text_renderer.character_count == 0)
	{
		ui_manager.bold_text_renderer = ui_manager.text_renderer;
	}
	glGenVertexArrays(1, &ui_manager.graphics.quad_vao);
	glBindVertexArray(ui_manager.graphics.quad_vao);
	glGenBuffers(1, &ui_manager.graphics.quad_vbo);
	glBindBuffer(GL_ARRAY_BUFFER, ui_manager.graphics.quad_vbo);
	glBufferData(GL_ARRAY_BUFFER, MAX_VERTICES * sizeof(Vertex), NULL, GL_STREAM_DRAW);


	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));

	glEnableVertexAttribArray(1);	
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normals));


	glEnableVertexAttribArray(4);	
	glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, size));



	glEnableVertexAttribArray(3);
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tex_coords));

	glEnableVertexAttribArray(5);
	glVertexAttribPointer(5, 1, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, radius));

	glEnableVertexAttribArray(6);
	glVertexAttribIPointer(6, 1, GL_UNSIGNED_INT, sizeof(Vertex), (void*)offsetof(Vertex, flags));



	//TODO: Maybe use flags to determine what ui can or cant by rounded or can just be a straight circle

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

//	memset(ui_manager.free_elements, 0, sizeof(Ui_Element) * MAX_ELEMENTS);

}

static u64 get_hashed_val(const char* str)
{
	u64 hash = 5361;
	u64 str_val = 0;
	u8 c;

	while((c = (u8)*str++))
	{
		hash = ((hash << 5) + hash) + c;
	}
	return hash;
}

Ui_State_View ui_get_or_set_state(const char* name)
{
	

	u32* state_flag = NULL;
	Ui_State_View state;
	state.state_flags = NULL;
	state.saved_rect = NULL;
	u64 val = get_hashed_val(name);
	for(u64 idx = 0; idx < MAX_ELEMENTS; ++idx)
	{
		if(val == ui_manager.events.state.event_id[idx])
		{
			state.state_flags = &ui_manager.events.state.state_flags[idx];
			state.saved_rect = &ui_manager.events.state.saved_rect[idx];
			state.event_id = &ui_manager.events.state.event_id[idx];
			return state;
		}
	}

	if(ui_manager.events.state.state_count >= MAX_ELEMENTS)
	{
		fprintf(stderr, "Allocated too many states\n");
		return state;
	}
	//UNSAFE
	//BUG:
	strncpy(ui_manager.events.state.name[ui_manager.events.state.state_count], name, 64);
	ui_manager.events.state.saved_rect[ui_manager.events.state.state_count]  = (Vec4f){0, 0, 0, 0};   // <-- clear stale data


	ui_manager.events.state.state_flags[ui_manager.events.state.state_count] = UI_NIL_FLAG;
	ui_manager.events.state.event_id[ui_manager.events.state.state_count] = get_hashed_val(ui_manager.events.state.name[ui_manager.events.state.state_count]);
	state.state_flags = &ui_manager.events.state.state_flags[ui_manager.events.state.state_count];
	state.saved_rect = &ui_manager.events.state.saved_rect[ui_manager.events.state.state_count];
	state.event_id = &ui_manager.events.state.event_id[ui_manager.events.state.state_count];
	ui_manager.events.state.state_count++;
	return state;


}

bool is_mouse_in_rect(Vec4f rect)
{
	float mx = ui_manager.events.mouse_pos.x;
	float my = ui_manager.events.mouse_pos.y;
	return mx >= rect.x && mx <= rect.w && my >= rect.y && my <= rect.h;	

}

Vertex build_ui_vertex(float x, float y, float u, float v_coord, Color c, glm::vec3 size, float roundedness, u32 flags) 
{
    Vertex v{};
    v.position    = glm::vec3(x, y, 0.0f);
    v.color       = glm::vec4(c.x, c.y, c.w, c.h); 
    v.normals     = glm::vec3(0.0f, 0.0f, 1.0f);   
    v.tex_coords  = glm::vec2(u, v_coord);
    v.size        = size; 
	v.radius	  = roundedness;
	v.flags		  = flags;
    return v;
}


void push_rect(float x0, float y0, float x1, float y1, Color color, glm::vec3 size, float roundedness, u32 flags)
{
    if(ui_manager.vertex_count + 6 > MAX_VERTICES)
    {
        fprintf(stderr, "Unable to push rect\n");
        return;
    }
    u64 vc = ui_manager.vertex_count;

    ui_manager.vertex_buffer[vc + 0] = build_ui_vertex(x0, y0, 0.0f, 0.0f, color, size, roundedness, flags);
    ui_manager.vertex_buffer[vc + 1] = build_ui_vertex(x0, y1, 0.0f, 1.0f, color, size, roundedness, flags);
    ui_manager.vertex_buffer[vc + 2] = build_ui_vertex(x1, y0, 1.0f, 0.0f, color, size, roundedness, flags);

    ui_manager.vertex_buffer[vc + 3] = build_ui_vertex(x1, y0, 1.0f, 0.0f, color, size, roundedness, flags);
    ui_manager.vertex_buffer[vc + 4] = build_ui_vertex(x0, y1, 0.0f, 1.0f, color, size, roundedness, flags);
    ui_manager.vertex_buffer[vc + 5] = build_ui_vertex(x1, y1, 1.0f, 1.0f, color, size, roundedness, flags);

    ui_manager.vertex_count += 6;
}


void push_text_rect(float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1, Color color, glm::vec3 size, float roundedness, u32 flags)
{
    if(ui_manager.icon_vertex_count + 6 > MAX_VERTICES)
    {
        fprintf(stderr, "Unable to push rect\n");
        return;
    }
    u64 vc = ui_manager.icon_vertex_count;

    ui_manager.icon_vertex_buffer[vc + 0] = build_ui_vertex(x0, y0, u0, v0, color, size, roundedness, flags);
    ui_manager.icon_vertex_buffer[vc + 1] = build_ui_vertex(x0, y1, u0, v1, color, size, roundedness, flags);
    ui_manager.icon_vertex_buffer[vc + 2] = build_ui_vertex(x1, y0, u1, v0, color, size, roundedness, flags);

    ui_manager.icon_vertex_buffer[vc + 3] = build_ui_vertex(x1, y0, u1, v0, color, size, roundedness, flags);
    ui_manager.icon_vertex_buffer[vc + 4] = build_ui_vertex(x0, y1, u0, v1, color, size, roundedness, flags);
    ui_manager.icon_vertex_buffer[vc + 5] = build_ui_vertex(x1, y1, u1, v1, color, size, roundedness, flags);

    ui_manager.icon_vertex_count += 6;
}




void ui_events(Platform* platform)
{
	if(platform_event_key_handle(platform, MOUSE_KEY_LBUTTON, MOUSE_KEY_LPRESS))
	{
		ui_manager.events.mouse_click = true;

	}else if(platform_event_key_handle(platform, MOUSE_KEY_LBUTTON, MOUSE_KEY_LRELEASED)){
		ui_manager.events.mouse_click = false;

	}

	event_mouse_movement(&platform->platform_handle.platform_event);
	ui_manager.events.mouse_wheel_delta = event_get_mouse_wheel_delta(&platform->platform_handle.platform_event);
	ui_manager.events.mouse_pos.x = platform->platform_handle.platform_event.mouse_pos_x;
	ui_manager.events.mouse_pos.y = platform->platform_handle.platform_event.mouse_pos_y;
}


#define INNER_RECT 0
#define BORDER_RECT 1

void ui_init_panel(const char* name,  Vec2f position, Vec2f size, float border_thickness, Color color, u32 flags, Color border_color)
{

	Ui_Element ui{};
	ui.type = UI_PANEL;
	ui.child_idx = -1; // -1 means no children yet
	ui.next_sibling_idx = 0; 
	ui.parent_idx = -1; // -1 means in this case panels are always parents and they will never be children
	ui.panel.panel_thickness = border_thickness;

	ui.panel.panel_flags |= flags;
	Ui_State_View loaded_state = ui_get_or_set_state(name);

	float x = position.x;
    float y = position.y;
    float w = size.x;
    float h = size.y;
	
	

    ui.panel.rect[BORDER_RECT].x = x;
    ui.panel.rect[BORDER_RECT].y = y;
    ui.panel.rect[BORDER_RECT].w = x + w; 
    ui.panel.rect[BORDER_RECT].h = y + h; 
	


    ui.panel.rect[INNER_RECT].x = x + border_thickness;
    ui.panel.rect[INNER_RECT].y = y + border_thickness;
    ui.panel.rect[INNER_RECT].w = (x + w) - border_thickness; 
    ui.panel.rect[INNER_RECT].h = (y + h) - border_thickness; 


	
    ui.panel.color[INNER_RECT] = color;




    glm::vec3 border_size = glm::vec3(w, h, 0.0f);
    glm::vec3 inner_size  = glm::vec3(w - (border_thickness * 2.0f), h - (border_thickness * 2.0f), 0.0f);
	//printf("Mouse pos x: %f\n", ui_manager.events.mouse_pos.x);
	//
	//Flip y if its a UI_PANEL_OPENGL_SURFACE_FLAG
	
	Vec4f bounding_box = ui.panel.rect[BORDER_RECT];

	if(flags & UI_PANEL_OPENGL_SURFACE_FLAG)
	{
		// drawn rect is y-up, mouse is y-down: mirror the vertical edges into mouse space
		float top    = (*ui_manager.window_height) + ui.panel.rect[BORDER_RECT].h;
		float bottom = (*ui_manager.window_height) + ui.panel.rect[BORDER_RECT].y;
		bounding_box.y = top;
		bounding_box.h = bottom;
	}

	bool mouse_in = is_mouse_in_rect(ui.panel.rect[BORDER_RECT]);

    if ((flags & UI_PANEL_OPENGL_SURFACE_FLAG))
	{
		if(mouse_in)
		{
			ui_manager.events.selected_ui_element = ui_manager.element_count;
			ui.panel.panel_flags |= UI_HOVER_FLAG;
			(*loaded_state.state_flags) |= ui.panel.panel_flags;
			
		}else{
			(*loaded_state.state_flags) &= ~UI_HOVER_FLAG;
		}

	}


	if((flags & UI_PANEL_SET_BORDER_FLAG))
	{
		ui.panel.color[BORDER_RECT] = border_color;
	}
	else{
		ui.panel.color[BORDER_RECT] = (Color){ color.x * 0.5f, color.y * 0.5f, color.w * 0.5f, color.h};
	}

	if((*loaded_state.state_flags) & UI_HOVER_FLAG)
	{
		ui.panel.color[BORDER_RECT] = (Color){ color.x + 0.5f, color.y + 0.5f, color.w + 0.5f, color.h};
	}
	push_rect(
        ui.panel.rect[BORDER_RECT].x, ui.panel.rect[BORDER_RECT].y, 
        ui.panel.rect[BORDER_RECT].w, ui.panel.rect[BORDER_RECT].h, 
        ui.panel.color[BORDER_RECT], border_size, 0.0f, NOT_CIRCLE_FLAG
    ); 


    if (!(flags & UI_PANEL_OPENGL_SURFACE_FLAG))
    {
	
        push_rect(
            ui.panel.rect[INNER_RECT].x, ui.panel.rect[INNER_RECT].y, 
            ui.panel.rect[INNER_RECT].w, ui.panel.rect[INNER_RECT].h, 
            ui.panel.color[INNER_RECT], inner_size, 0.0f, NOT_CIRCLE_FLAG
        ); 
    }


	
	if(ui_manager.element_count >= ui_manager.element_capacity)
	{
		fprintf(stderr, "Reached max vertices in ui\n");
		return;
	}
	ui_manager.elements[ui_manager.element_count] = ui;
	ui_manager.parent_stack[ui_manager.element_count] = ui_manager.element_count;

	ui_manager.current_panel_idx = ui_manager.element_count;
	ui_manager.element_count++;
	ui_manager.panel_count++;

}
void ui_panel_end()
{
	
	s64 idx = ui_manager.element_count - 1;
	if(ui_manager.elements[idx].type != UI_PANEL
	 || ui_manager.elements[idx].type == UI_NIL)
		return;
	

	ui_manager.row_count = 0;
	ui_manager.element_count--;

}


void ui_row_set(Ui_Alignment alignment, Vec2f position, float height, float margin)
{
	if(ui_manager.elements[ui_manager.current_panel_idx].type != UI_PANEL)
		return;
	ui_manager.row_data.row_alignment = alignment;
	ui_manager.row_data.size.x = ui_manager.elements[ui_manager.current_panel_idx].panel.rect[INNER_RECT].w;
	ui_manager.row_data.size.y = height;
	ui_manager.row_data.position = position;
	ui_manager.row_data.position.x += ui_manager.elements[ui_manager.current_panel_idx].panel.rect[INNER_RECT].x;

	ui_manager.row_data.position.y += ui_manager.elements[ui_manager.current_panel_idx].panel.rect[INNER_RECT].y + (height * ui_manager.row_count);
	ui_manager.row_data.margin = margin; //Applies the margin for the next row Y positional values
	ui_manager.row_data.position.y += margin;
	ui_manager.row_count++;
	
}


void ui_row_end()
{

	ui_manager.row_data = (Row_Data){0};
}


void ui_row_set_item_margin(float item_margin)
{
	ui_manager.row_data.current_row_item_margin = item_margin;
}
void ui_set_element_alignment(Ui_Alignment alignment);


#define BUTTON_THICKNESS 5.0f
bool ui_push_button(const char* tag, Vec2f position, Vec2f size, Color inner_color, Color outer_color, u32 flags,float border_thickness)
{
	bool is_pressed = false;

	s32 parent_idx = -1;
    if (ui_manager.element_count > 0)
    {
        s32 last_idx = ui_manager.element_count - 1;
        if (ui_manager.elements[last_idx].type == UI_PANEL)
        {
            parent_idx = last_idx;
            position.x += ui_manager.elements[parent_idx].panel.rect[INNER_RECT].x;
            position.y += ui_manager.elements[parent_idx].panel.rect[INNER_RECT].y;
        }else if(ui_manager.elements[last_idx].type == UI_CONTAINER){
			parent_idx = last_idx;
            position.x += ui_manager.elements[parent_idx].container.rect[INNER_RECT].x;
            position.y += ui_manager.elements[parent_idx].container.rect[INNER_RECT].y;

		}

    }	
	Ui_Element ui{};
	ui.type = UI_BUTTON;
	ui.child_idx = -1; // -1 means no children yet
	ui.next_sibling_idx = 0; 
	ui.parent_idx = parent_idx; // Its immediate parent
	ui.button.button_flags |= flags;
	
	Ui_State_View loaded_state = ui_get_or_set_state(tag);

	float x = position.x;
    float y = position.y;
    float w = size.x;
    float h = size.y;
	

	if(ui_manager.row_data.row_alignment == UI_ALIGNMENT_AUTO || ui_manager.row_data.row_alignment == UI_ALIGNMENT_LEFT)
	{
		
		x = ui_manager.row_data.position.x + ((ui_manager.row_data.item_count * w) + (ui_manager.row_data.item_count * ui_manager.row_data.current_row_item_margin));
		y = ui_manager.row_data.position.y;
		ui_manager.row_data.item_count++;
		
	}else if(ui_manager.row_data.row_alignment == UI_ALIGNMENT_CENTER)
	{
		x = (ui_manager.row_data.position.x + ((ui_manager.row_data.size.x * 0.5f) - w) + ((ui_manager.row_data.item_count * w) + (ui_manager.row_data.item_count * ui_manager.row_data.current_row_item_margin))) + ui_manager.row_data.current_row_item_margin;
		y = ui_manager.row_data.position.y;
		ui_manager.row_data.item_count++;
	}else if(ui_manager.row_data.row_alignment == UI_ALIGNMENT_RIGHT)
	{
		x = ((ui_manager.row_data.size.x - w) - ((ui_manager.row_data.item_count * w) + (ui_manager.row_data.item_count * ui_manager.row_data.current_row_item_margin))) + ui_manager.row_data.current_row_item_margin;
		y = ui_manager.row_data.position.y;
		ui_manager.row_data.item_count++;
	}
		
	if((ui.button.button_flags & UI_BUTTON_BORDER_SHADOWED_FLAG))
	{
	    ui.button.rect[BORDER_RECT].x = x;
		ui.button.rect[BORDER_RECT].y = y;
		ui.button.rect[BORDER_RECT].w = x + w; 
		ui.button.rect[BORDER_RECT].h = (y + h) + border_thickness; 
		ui.button.rect[INNER_RECT].x = x;
		ui.button.rect[INNER_RECT].y = y;
		ui.button.rect[INNER_RECT].w = (x + w); 
		ui.button.rect[INNER_RECT].h = (y + h); 




	}else{
		ui.button.rect[BORDER_RECT].x = x;
		ui.button.rect[BORDER_RECT].y = y;
		ui.button.rect[BORDER_RECT].w = x + w; 
		ui.button.rect[BORDER_RECT].h = y + h; 
		ui.button.rect[INNER_RECT].x = x + border_thickness;
		ui.button.rect[INNER_RECT].y = y + border_thickness;
		ui.button.rect[INNER_RECT].w = (x + w) - border_thickness; 
		ui.button.rect[INNER_RECT].h = (y + h) - border_thickness; 




	}
    	
	ui.button.color[BORDER_RECT] = outer_color;

    glm::vec3 border_size = glm::vec3(w, h, 0.0f);
    glm::vec3 inner_size  = glm::vec3(w - (border_thickness * 2.0f), h - (border_thickness * 2.0f), 0.0f);
	bool mouse_in = is_mouse_in_rect(ui.button.rect[INNER_RECT]);	

  	if(ui_manager.events.mouse_click && mouse_in)
	{
		ui.button.button_flags |= UI_PRESSED_FLAG;
		(*loaded_state.state_flags) |= ui.button.button_flags;
		is_pressed = true;
			
	}else{

		(*loaded_state.state_flags) = UI_NIL_FLAG;
	}


	if((*loaded_state.state_flags) & UI_PRESSED_FLAG)
	{

		ui.button.color[INNER_RECT] = (Color){inner_color.x * 1.5f, inner_color.y * 1.5f, inner_color.w * 1.5f, inner_color.h};
		float press = border_thickness * 0.75f;   // 1.0f = fully flat, lower = thicker leftover edge
		ui.button.rect[BORDER_RECT].y += press;
		ui.button.rect[INNER_RECT].y  += press;
		ui.button.rect[INNER_RECT].h  += press;
		//ui.button.rect[INNER_RECT].y 
	}else{

		ui.button.color[INNER_RECT] = inner_color;
	}

	push_rect(
        ui.button.rect[BORDER_RECT].x, ui.button.rect[BORDER_RECT].y, 
        ui.button.rect[BORDER_RECT].w, ui.button.rect[BORDER_RECT].h, 
        ui.button.color[BORDER_RECT], border_size, 0.0f, NOT_CIRCLE_FLAG
    ); 

	push_rect(
            ui.button.rect[INNER_RECT].x, ui.button.rect[INNER_RECT].y, 
            ui.button.rect[INNER_RECT].w, ui.button.rect[INNER_RECT].h, 
            ui.button.color[INNER_RECT], inner_size, 0.0f, NOT_CIRCLE_FLAG
        );



	if(ui_manager.element_count >= ui_manager.element_capacity)
	{
		fprintf(stderr, "Reached max vertices in ui\n");
		return false;
	}
	ui_manager.elements[ui_manager.element_count] = ui;
	ui_manager.element_count++;

	return is_pressed;
}
void ui_button_end()
{
	s64 idx = ui_manager.element_count - 1;
	if(ui_manager.elements[idx].type != UI_BUTTON
	 || ui_manager.elements[idx].type == UI_NIL)
		return;

	ui_manager.element_count--;

}

#define SLIDER_THICKNESS 10.0f

s64 ui_push_slider(const char* tag, Vec2f position, Vec2f size, Color color, Vec2i ranges, bool auto_play, s64* new_val, u32 flags, float slider_speed)
{

    if (ui_manager.element_count >= ui_manager.element_capacity)
    {
        fprintf(stderr, "Reached max vertices in ui\n");
        return -1;
    }

    s64 current_val = ranges.x;
    s32 parent_idx = -1;
    if (ui_manager.element_count > 0)
    {
        s32 last_idx = ui_manager.element_count - 1;
        if (ui_manager.elements[last_idx].type == UI_PANEL)
        {
            parent_idx = last_idx;
            position.x += ui_manager.elements[parent_idx].panel.rect[INNER_RECT].x;
            position.y += ui_manager.elements[parent_idx].panel.rect[INNER_RECT].y;
        }
    }

    Ui_Element ui{};
    ui.type = UI_SLIDER;
    ui.slider.slider_flags = flags;
    ui.parent_idx = parent_idx;

	Ui_State_View loaded_state = ui_get_or_set_state(tag);

    float x = position.x;
    float y = position.y;
    float w = size.x;
    float h = size.y;
	if(ui_manager.row_data.row_alignment == UI_ALIGNMENT_AUTO || ui_manager.row_data.row_alignment == UI_ALIGNMENT_LEFT)
	{
		
		x = ui_manager.row_data.position.x + ((ui_manager.row_data.item_count * w) + (ui_manager.row_data.item_count * ui_manager.row_data.current_row_item_margin));
		y = ui_manager.row_data.position.y;
		ui_manager.row_data.item_count++;
		
	}else if(ui_manager.row_data.row_alignment == UI_ALIGNMENT_CENTER)
	{
		x = (ui_manager.row_data.position.x + ((ui_manager.row_data.size.x * 0.5f) - w) + ((ui_manager.row_data.item_count * w) + (ui_manager.row_data.item_count * ui_manager.row_data.current_row_item_margin))) + ui_manager.row_data.current_row_item_margin;
		y = ui_manager.row_data.position.y;
		ui_manager.row_data.item_count++;
	}else if(ui_manager.row_data.row_alignment == UI_ALIGNMENT_RIGHT)
	{
		x = ((ui_manager.row_data.size.x - w) - ((ui_manager.row_data.item_count * w) + (ui_manager.row_data.item_count * ui_manager.row_data.current_row_item_margin))) + ui_manager.row_data.current_row_item_margin;
		y = ui_manager.row_data.position.y;
		ui_manager.row_data.item_count++;
	}
	

	ui.slider.slide_rect[BORDER_RECT].x = x;
    ui.slider.slide_rect[BORDER_RECT].y = y;
    ui.slider.slide_rect[BORDER_RECT].w = x + w;
    ui.slider.slide_rect[BORDER_RECT].h = y + h;



	float track_left  = x + SLIDER_THICKNESS;
	float track_right = (x + w) - SLIDER_THICKNESS;

	float knob_h = h * 0.75f;
	float knob_w = knob_h; // Keep 1:1 square ratio

	float center_y     = y + (h * 0.5f);
	float inner_top    = center_y - (knob_h * 0.5f);
	float inner_bottom = center_y + (knob_h * 0.5f);

	float travel = (track_right - track_left) - knob_w;	
    if (travel < 1.0f) travel = 1.0f;

    Vec4f* saved = loaded_state.saved_rect;
    if (saved->w == 0.0f)
    {
        if      (flags & UI_SLIDER_AT_MIDDLE_FLAG) saved->x = 0.5f;
        else if (flags & UI_SLIDER_AT_END_FLAG)    saved->x = 1.0f;
        else                                       saved->x = 0.0f;
        saved->w = 1.0f;
    }

    // current knob rect from saved t (used for hit test)
    float knob_left = track_left + saved->x * travel;
    Vec4f knob_rect = { knob_left, inner_top, knob_left + knob_w, inner_bottom };
    bool mouse_in = is_mouse_in_rect(knob_rect);

    u32* state_flags = loaded_state.state_flags;


	if(!auto_play)
	{
		if (ui_manager.events.mouse_click)
		{
			if (mouse_in)
			{
				(*state_flags) |= UI_SLIDER_SLIDING_FLAG;
			}
		}else{

			(*state_flags) &= ~UI_SLIDER_SLIDING_FLAG;

		}
	}
    


	



	//static float test_val = saved->x;
	//test_val += 0.01f;

    if ((*state_flags) & UI_SLIDER_SLIDING_FLAG && !auto_play && !is_popup_active())
    {
		
        float t = (ui_manager.events.mouse_pos.x - (knob_w * 0.5f) - track_left) / travel;
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;

		ui_manager.events.knob_current_travel_time = t;
		const float DAMPING_EFFECT = 100.0f;
		saved->x = smooth_toward(saved->x, t, DAMPING_EFFECT, (*ui_manager.events.delta_time));
        knob_left = track_left + t * travel;

    }else if(auto_play && !is_popup_active()){
		ui_manager.events.knob_current_travel_time += my_lerp(saved->x, travel, (*ui_manager.events.delta_time), slider_speed);
		float t = ui_manager.events.knob_current_travel_time;
        if (t < 0.0f) t = 0.0f;
        if (t >= 1.0f) 
		{
			t = 0.0f;
			ui_manager.events.knob_current_travel_time = 0.0f;
		}
		ui_manager.events.knob_current_travel_time = t;
        saved->x = t;
        knob_left = track_left + t * travel;

	}

    ui.slider.slide_rect[INNER_RECT].x = knob_left;
    ui.slider.slide_rect[INNER_RECT].y = inner_top;
    ui.slider.slide_rect[INNER_RECT].w = knob_left + knob_w;   // right edge
    ui.slider.slide_rect[INNER_RECT].h = inner_bottom;         // bottom edge

    ui.slider.slide_color[BORDER_RECT] = (Vec4f){ color.x * 0.5f, color.y * 0.5f, color.w * 0.5f, color.h };
    ui.slider.slide_color[INNER_RECT]  = color;

    glm::vec3 border_size = glm::vec3(w, h, 0.0f);
    glm::vec3 inner_size  = glm::vec3(knob_w, knob_h, 0.0f);

    push_rect(
        ui.slider.slide_rect[BORDER_RECT].x, ui.slider.slide_rect[BORDER_RECT].y,
        ui.slider.slide_rect[BORDER_RECT].w, ui.slider.slide_rect[BORDER_RECT].h,
        ui.slider.slide_color[BORDER_RECT], border_size, 0.0f, NOT_CIRCLE_FLAG
    );

    push_rect(
        ui.slider.slide_rect[INNER_RECT].x, ui.slider.slide_rect[INNER_RECT].y,
        ui.slider.slide_rect[INNER_RECT].w, ui.slider.slide_rect[INNER_RECT].h,
        ui.slider.slide_color[INNER_RECT], inner_size, 0.5f, IS_CIRCLE_FLAG
    ); 

    ui_manager.elements[ui_manager.element_count] = ui;
    ui_manager.element_count++;
    current_val = ranges.x + (s64)((float)(ranges.y - ranges.x) * saved->x + 0.5f);

    if ((*state_flags) & UI_SLIDER_SLIDING_FLAG && !auto_play)
	{ 
		(*new_val) = current_val; 
	} 

	if((current_val != (*new_val) && !auto_play) && !is_popup_active())
	{
		if((*new_val) < 0)
			(*new_val) = 0;
	
		if(current_val > (*new_val))
			ui_manager.events.knob_current_travel_time -= my_lerp(saved->x, travel, (*ui_manager.events.delta_time), slider_speed);
		if(current_val < (*new_val))
			ui_manager.events.knob_current_travel_time += my_lerp(saved->x, travel, (*ui_manager.events.delta_time), slider_speed);


		float t = ui_manager.events.knob_current_travel_time;
        if (t < 0.0f) t = 0.0f;
        if (t >= 1.0f) 
		{
			t = 0.0f;
			ui_manager.events.knob_current_travel_time = 0.0f;
		}
        saved->x = t;
		ui_manager.events.knob_current_travel_time = t;
        knob_left = track_left + t * travel;
		(*new_val) = ranges.x + (s64)((float)(ranges.y - ranges.x) * saved->x + 0.5f);

		current_val = (*new_val);
	}
	if(is_popup_active())
	{
		saved->x = 0;
		ui_manager.events.knob_current_travel_time = 0.0f;
		current_val = 0;
		auto_play = false;
	}

    return current_val;
}



void ui_slider_end()
{
	s64 idx = ui_manager.element_count - 1;
	if(ui_manager.elements[idx].type != UI_SLIDER
	 || ui_manager.elements[idx].type == UI_NIL)
		return;

	ui_manager.element_count--;


}
#define DEFAULT_SLIDER_TEXT_OFFSET_Y 25

void ui_push_text(const char* text, Vec2f position, f32 scale, Color color, u32 flags, float width, float height, Vec2f text_padding, Color rect_color)
{
    if (ui_manager.element_count >= ui_manager.element_capacity)
    {
        fprintf(stderr, "Reached max vertices in ui\n");
        return;
    }

    s32 parent_idx = -1;
	bool parent_is_slider = false;
	bool parent_is_button = false;
	bool parent_is_toggle = false;
	u32 current_sub_text_count = 0;
	float rect_width = 0;


	if(width == 0)
	{
		rect_width = measure_text_width(&ui_manager.text_renderer, (const u8*)text, scale);
	}else{
		rect_width = width;
	}





	

    if (ui_manager.element_count > 0)
    {
        s32 last_idx = ui_manager.element_count - 1;
        if (ui_manager.elements[last_idx].type == UI_PANEL)
        {
            parent_idx = last_idx;
            position.x += ui_manager.elements[parent_idx].panel.rect[INNER_RECT].x;
            position.y += ui_manager.elements[parent_idx].panel.rect[INNER_RECT].y;
        }else if(ui_manager.elements[last_idx].type == UI_CONTAINER)
		{
			parent_idx = last_idx;
            position.x += ui_manager.elements[parent_idx].container.rect[INNER_RECT].x;
            position.y += ui_manager.elements[parent_idx].container.rect[INNER_RECT].y;

		}else if(ui_manager.elements[last_idx].type == UI_SLIDER){
			parent_idx = last_idx;
			parent_is_slider = true;
			current_sub_text_count = ui_manager.elements[parent_idx].slider.sub_text_count;
		//	fprintf(stderr, "Slider is the parent of this text\n");
			if(ui_manager.elements[parent_idx].slider.slider_flags & UI_SLIDER_BOTTOM_SUBTEXT_FLAG)
			{
				position.x += ui_manager.elements[parent_idx].slider.slide_rect[BORDER_RECT].x + (width * current_sub_text_count);
				position.y += ui_manager.elements[parent_idx].slider.slide_rect[BORDER_RECT].y + DEFAULT_SLIDER_TEXT_OFFSET_Y;
				
			}
			++ui_manager.elements[parent_idx].slider.sub_text_count;

		}else if(ui_manager.elements[last_idx].type == UI_BUTTON){

			parent_idx = last_idx;
			parent_is_button = true;
			position.x += ui_manager.elements[parent_idx].button.rect[INNER_RECT].x;
			position.y += ui_manager.elements[parent_idx].button.rect[INNER_RECT].y;
			
		}else if(ui_manager.elements[last_idx].type == UI_TOGGLE){

			parent_idx = last_idx;
			parent_is_toggle = true;
			position.x += ui_manager.elements[parent_idx].toggle.rect[BORDER_RECT].x;
			position.y += ui_manager.elements[parent_idx].toggle.rect[BORDER_RECT].y;
		}
	}
	if(!parent_is_slider && !parent_is_button && !parent_is_toggle)
	{
		if(ui_manager.row_data.row_alignment == UI_ALIGNMENT_AUTO || ui_manager.row_data.row_alignment == UI_ALIGNMENT_LEFT)
		{
			
			position.x = ui_manager.row_data.position.x + ((ui_manager.row_data.item_count * scale ) + (ui_manager.row_data.item_count * ui_manager.row_data.current_row_item_margin));
			position.y = ui_manager.row_data.position.y;
			ui_manager.row_data.item_count++;
			
		}else if(ui_manager.row_data.row_alignment == UI_ALIGNMENT_CENTER)
		{
			position.x = (ui_manager.row_data.position.x + ((ui_manager.row_data.size.x * 0.5f) - scale) + ((ui_manager.row_data.item_count * scale) + (ui_manager.row_data.item_count * ui_manager.row_data.current_row_item_margin))) + ui_manager.row_data.current_row_item_margin;
			position.y = ui_manager.row_data.position.y;
			ui_manager.row_data.item_count++;
		}else if(ui_manager.row_data.row_alignment == UI_ALIGNMENT_RIGHT)
		{
			position.x = ((ui_manager.row_data.size.x - scale) - ((ui_manager.row_data.item_count * scale) + (ui_manager.row_data.item_count * ui_manager.row_data.current_row_item_margin))) + ui_manager.row_data.current_row_item_margin;
			position.y = ui_manager.row_data.position.y;
			ui_manager.row_data.item_count++;
		}
	}

	


	
	
	Ui_Element ui;
	ui.type = UI_TEXT;
	ui.parent_idx = parent_idx;
	ui.text.pos.x = position.x;
	ui.text.pos.y = position.y;
	ui.text.color = color;
	ui.text.scale = scale;
	ui.text.text_flags |= flags;
	if((flags & UI_TEXT_INCLUDE_RECT_FLAG))
	{
		ui.text.text_rect.x = position.x;
		ui.text.text_rect.y = position.y;
		float offset = flags & UI_TEXT_RENDER_BOLD_FLAG ? 2.5 : 2;
		ui.text.text_rect.w = position.x + rect_width + (text_padding.x * offset);
		ui.text.text_rect.h = position.y + height;
		ui.text.text_rect_color = rect_color;

		ui.text.pos.x += text_padding.x;
		ui.text.pos.y += text_padding.y;

		glm::vec3 size = glm::vec3(rect_width,height, 0.0f);
		 push_rect(
			ui.text.text_rect.x, ui.text.text_rect.y,
			ui.text.text_rect.w, ui.text.text_rect.h,
			ui.text.text_rect_color, size, 0.0f, NOT_CIRCLE_FLAG
		 );

	}

	
	ui.text.text = text;
	
	ui_manager.elements[ui_manager.element_count] = ui;
	ui_manager.text[ui_manager.text_count] = ui.text;
	ui_manager.text_count++;	
    ui_manager.element_count++;




	
}




void ui_text_end()
{
	s64 idx = ui_manager.element_count - 1;
	if(ui_manager.elements[idx].type != UI_TEXT
	 || ui_manager.elements[idx].type == UI_NIL)
		return;

	ui_manager.element_count--;


}



void ui_push_toggle(const char* tag, Vec2f position, Vec2f size, Color inner_color, Color outer_color, bool* state,  u32 flags, float border_thickness, 
					const String16 labels[2], Color text_colors[2])
{
	s32 parent_idx = -1;
	if (ui_manager.element_count > 0)
    {
        s32 last_idx = ui_manager.element_count - 1;
        if (ui_manager.elements[last_idx].type == UI_PANEL)
        {
            parent_idx = last_idx;
            position.x += ui_manager.elements[parent_idx].panel.rect[INNER_RECT].x;
            position.y += ui_manager.elements[parent_idx].panel.rect[INNER_RECT].y;
        }else if(ui_manager.elements[last_idx].type == UI_CONTAINER)
		{
			parent_idx = last_idx;
            position.x += ui_manager.elements[parent_idx].container.rect[INNER_RECT].x;
            position.y += ui_manager.elements[parent_idx].container.rect[INNER_RECT].y;
		}
    }


	Ui_Element ui;
	ui.type = UI_TOGGLE;
	ui.parent_idx = parent_idx; // Its immediate parent
	ui.toggle.toggle_flags |= flags;
	
	Ui_State_View loaded_state = ui_get_or_set_state(tag);

	if((*loaded_state.state_flags) & UI_NIL_FLAG)
	{
		*loaded_state.state_flags |= (*state == true) ? UI_TOGGLE_SWITCHED_ON_FLAG : UI_TOGGLE_SWITCHED_OFF_FLAG;
	}

	float x = position.x;
    float y = position.y;
    float w = size.x;
    float h = size.y;
	

	if(ui_manager.row_data.row_alignment == UI_ALIGNMENT_AUTO || ui_manager.row_data.row_alignment == UI_ALIGNMENT_LEFT)
	{
		
		x = ui_manager.row_data.position.x + ((ui_manager.row_data.item_count * w) + (ui_manager.row_data.item_count * ui_manager.row_data.current_row_item_margin));
		y = ui_manager.row_data.position.y;
		ui_manager.row_data.item_count++;
		
	}else if(ui_manager.row_data.row_alignment == UI_ALIGNMENT_CENTER)
	{
		x = (ui_manager.row_data.position.x + ((ui_manager.row_data.size.x * 0.5f) - w) + ((ui_manager.row_data.item_count * w) + (ui_manager.row_data.item_count * ui_manager.row_data.current_row_item_margin))) + ui_manager.row_data.current_row_item_margin;
		y = ui_manager.row_data.position.y;
		ui_manager.row_data.item_count++;
	}else if(ui_manager.row_data.row_alignment == UI_ALIGNMENT_RIGHT)
	{
		x = ((ui_manager.row_data.size.x - w) - ((ui_manager.row_data.item_count * w) + (ui_manager.row_data.item_count * ui_manager.row_data.current_row_item_margin))) + ui_manager.row_data.current_row_item_margin;
		y = ui_manager.row_data.position.y;
		ui_manager.row_data.item_count++;
	}


	ui.toggle.rect[BORDER_RECT].x = x;
	ui.toggle.rect[BORDER_RECT].y = y;
	ui.toggle.rect[BORDER_RECT].w = x + w; 
	ui.toggle.rect[BORDER_RECT].h = y + h; 
	ui.toggle.color[BORDER_RECT] = outer_color;

	
	ui.toggle.color[INNER_RECT] = inner_color;
		
	float inner_left = x + border_thickness;
	float inner_right = (x + w) - border_thickness;
	float handle_width = (inner_right - inner_left) * 0.5f;



	if ((*loaded_state.state_flags) & UI_TOGGLE_SWITCHED_ON_FLAG)
	{
	// ON: Handle sits on the left side of the track
		ui.toggle.rect[INNER_RECT].x = inner_left;
		ui.toggle.rect[INNER_RECT].w = inner_left + handle_width; // Right vertex
	}
	else if ((*loaded_state.state_flags) & UI_TOGGLE_SWITCHED_OFF_FLAG)
	{
	// OFF: Handle sits on the right side of the track
		ui.toggle.rect[INNER_RECT].x = inner_right - handle_width; // Left vertex
		ui.toggle.rect[INNER_RECT].w = inner_right;               // Right vertex
	}
	ui.toggle.rect[INNER_RECT].y = y + border_thickness;
	ui.toggle.rect[INNER_RECT].h = (y + h) - border_thickness; 

	glm::vec3 border_size = glm::vec3(w, h, 0.0f);
    glm::vec3 inner_size  = glm::vec3(w - (border_thickness * 2.0f), h - (border_thickness * 2.0f), 0.0f);

	 push_rect(
        ui.toggle.rect[BORDER_RECT].x, ui.toggle.rect[BORDER_RECT].y,
        ui.toggle.rect[BORDER_RECT].w, ui.toggle.rect[BORDER_RECT].h,
        ui.toggle.color[BORDER_RECT], border_size, 0.0, NOT_CIRCLE_FLAG
    );

    push_rect(
        ui.toggle.rect[INNER_RECT].x, ui.toggle.rect[INNER_RECT].y,
        ui.toggle.rect[INNER_RECT].w, ui.toggle.rect[INNER_RECT].h,
        ui.toggle.color[INNER_RECT], inner_size, 0.0, NOT_CIRCLE_FLAG
    ); 
	bool toggle_button_state = *state;
	


	ui_manager.elements[ui_manager.element_count] = ui;
    ui_manager.element_count++;


	//Render text
	if(flags & UI_TOGGLE_LABLED_FLAG)
	{
		Color toggled_color = text_colors[0];
		Color untoggled_color = text_colors[1];

		if(toggle_button_state)
		{
			ui_push_text((const char*)labels[0].string_data, (Vec2f){6.0f,3.0f}, 0.8f, toggled_color, UI_TEXT_RENDER_BOLD_FLAG);
			ui_text_end();
			ui_push_text((const char*)labels[1].string_data, (Vec2f){handle_width + 3.0f,3.0f}, 0.8f, untoggled_color, UI_TEXT_RENDER_BOLD_FLAG);
			ui_text_end();

		}else{
			ui_push_text((const char*)labels[0].string_data, (Vec2f){6.0f,3.0f}, 0.8f, untoggled_color, UI_TEXT_RENDER_BOLD_FLAG);
			ui_text_end();
			ui_push_text((const char*)labels[1].string_data, (Vec2f){handle_width + 3.0f,3.0f}, 0.8f, toggled_color, UI_TEXT_RENDER_BOLD_FLAG);
			ui_text_end();


		
			
		}
	}
	if (is_mouse_in_rect(ui.toggle.rect[INNER_RECT]))
	{
		if (ui_manager.events.mouse_click)
		{
			*loaded_state.state_flags |= UI_PRESSED_FLAG;
			*loaded_state.state_flags &= ~UI_RELEASED_FLAG;

			if (((*loaded_state.state_flags) & UI_TOGGLE_SWITCHED_ON_FLAG) && toggle_button_state)
			{
				*loaded_state.state_flags &= ~UI_TOGGLE_SWITCHED_ON_FLAG;
				*loaded_state.state_flags |= UI_TOGGLE_SWITCHED_OFF_FLAG;
			}
			else
			{
				*loaded_state.state_flags &= ~UI_TOGGLE_SWITCHED_OFF_FLAG;
				*loaded_state.state_flags |= UI_TOGGLE_SWITCHED_ON_FLAG;
			}

			*state = !(*state);
		}
		else
		{
			*loaded_state.state_flags &= ~UI_PRESSED_FLAG;
			*loaded_state.state_flags |= UI_RELEASED_FLAG;
		}
	}



}

void ui_toggle_end()
{
	s64 idx = ui_manager.element_count - 1;
	if(ui_manager.elements[idx].type != UI_TOGGLE
	 || ui_manager.elements[idx].type == UI_NIL)
		return;

	ui_manager.element_count--;


}



void ui_container_init(const char* name, Vec2f position, Vec2f size, Color color, Color border_color, float border_thickness, u32 flags)
{
	s32 parent_idx = -1;
	
	if (ui_manager.element_count > 0 && !(flags & UI_CONTAINER_POPUP_FLAG))
    {
        s32 last_idx = ui_manager.element_count - 1;
        if (ui_manager.elements[last_idx].type == UI_PANEL)
        {
            parent_idx = last_idx;
            position.x += ui_manager.elements[parent_idx].panel.rect[INNER_RECT].x;
            position.y += ui_manager.elements[parent_idx].panel.rect[INNER_RECT].y;
        }else if (ui_manager.elements[last_idx].type == UI_CONTAINER)
		{
			parent_idx = last_idx;
            position.x += ui_manager.elements[parent_idx].container.rect[INNER_RECT].x;
            position.y += ui_manager.elements[parent_idx].container.rect[INNER_RECT].y;

		}
	}
	Ui_Element ui{};
	ui.type = UI_CONTAINER;

	ui.container.container_flags |= flags;
	Ui_State_View loaded_state = ui_get_or_set_state(name);
	


	float x = position.x;
    float y = position.y;
    float w = size.x;
    float h = size.y;
	if(ui_manager.row_data.row_alignment == UI_ALIGNMENT_AUTO || ui_manager.row_data.row_alignment == UI_ALIGNMENT_LEFT)
	{
		
		x = ui_manager.row_data.position.x + ((ui_manager.row_data.item_count * w) + (ui_manager.row_data.item_count * ui_manager.row_data.current_row_item_margin));
		y = ui_manager.row_data.position.y;
		ui_manager.row_data.item_count++;
		
	}else if(ui_manager.row_data.row_alignment == UI_ALIGNMENT_CENTER)
	{
		x = (ui_manager.row_data.position.x + ((ui_manager.row_data.size.x * 0.5f) - w) + ((ui_manager.row_data.item_count * w) + (ui_manager.row_data.item_count * ui_manager.row_data.current_row_item_margin))) + ui_manager.row_data.current_row_item_margin;
		y = ui_manager.row_data.position.y;
		ui_manager.row_data.item_count++;
	}else if(ui_manager.row_data.row_alignment == UI_ALIGNMENT_RIGHT)
	{
		x = ((ui_manager.row_data.size.x - w) - ((ui_manager.row_data.item_count * w) + (ui_manager.row_data.item_count * ui_manager.row_data.current_row_item_margin))) + ui_manager.row_data.current_row_item_margin;
		y = ui_manager.row_data.position.y;
		ui_manager.row_data.item_count++;
	}
	


	
	

    ui.container.rect[BORDER_RECT].x = x;
    ui.container.rect[BORDER_RECT].y = y;
    ui.container.rect[BORDER_RECT].w = x + w; 
    ui.container.rect[BORDER_RECT].h = y + h; 
	

    ui.container.color[BORDER_RECT] = border_color;

    ui.container.rect[INNER_RECT].x = x + border_thickness;
    ui.container.rect[INNER_RECT].y = y + border_thickness;
    ui.container.rect[INNER_RECT].w = (x + w) - border_thickness; 
    ui.container.rect[INNER_RECT].h = (y + h) - border_thickness; 


	
    ui.container.color[INNER_RECT] = color;




    glm::vec3 border_size = glm::vec3(w, h, 0.0f);
    glm::vec3 inner_size  = glm::vec3(w - (border_thickness * 2.0f), h - (border_thickness * 2.0f), 0.0f);
	//printf("Mouse pos x: %f\n", ui_manager.events.mouse_pos.x);
	//
	//Flip y if its a UI_PANEL_OPENGL_SURFACE_FLAG
	
	Vec4f bounding_box = ui.panel.rect[BORDER_RECT];

	

	bool mouse_in = is_mouse_in_rect(ui.panel.rect[BORDER_RECT]);

   	push_rect(
        ui.container.rect[BORDER_RECT].x, ui.container.rect[BORDER_RECT].y, 
        ui.container.rect[BORDER_RECT].w, ui.container.rect[BORDER_RECT].h, 
        ui.container.color[BORDER_RECT], border_size, 0.0, NOT_CIRCLE_FLAG
    ); 


	
	push_rect(
		ui.container.rect[INNER_RECT].x, ui.container.rect[INNER_RECT].y, 
		ui.container.rect[INNER_RECT].w, ui.container.rect[INNER_RECT].h, 
		ui.container.color[INNER_RECT], inner_size, 0.0, NOT_CIRCLE_FLAG
	); 


	
	if(ui_manager.element_count >= ui_manager.element_capacity)
	{
		fprintf(stderr, "Reached max vertices in ui\n");
		return;
	}
	ui_manager.elements[ui_manager.element_count] = ui;
	ui_manager.parent_stack[ui_manager.element_count] = ui_manager.element_count;

	ui_manager.row_count++;
	ui_manager.element_count++;


}


void ui_container_end()
{
	
	s64 idx = ui_manager.element_count - 1;
	if(ui_manager.elements[idx].type != UI_CONTAINER
	 || ui_manager.elements[idx].type == UI_NIL)
		return;
	

	//ui_manager.row_count = 0;
	ui_manager.element_count--;

}



void ui_push_icon(Texture* texture, Vec4f texture_rect, Vec2f position, float scale, u32 flags, Color color)
{
	s32 parent_idx = -1;
	bool parent_is_button = false;
	if (ui_manager.element_count > 0)
    {
        s32 last_idx = ui_manager.element_count - 1;
        if (ui_manager.elements[last_idx].type == UI_PANEL)
        {
            parent_idx = last_idx;
            position.x += ui_manager.elements[parent_idx].panel.rect[INNER_RECT].x;
            position.y += ui_manager.elements[parent_idx].panel.rect[INNER_RECT].y;
        }else if(ui_manager.elements[last_idx].type == UI_BUTTON){

			parent_idx = last_idx;
			parent_is_button = true;
			position.x += ui_manager.elements[parent_idx].button.rect[INNER_RECT].x;
			position.y += ui_manager.elements[parent_idx].button.rect[INNER_RECT].y;
		}else if(ui_manager.elements[last_idx].type == UI_CONTAINER)
		{
			parent_idx = last_idx;
            position.x += ui_manager.elements[parent_idx].container.rect[INNER_RECT].x;
            position.y += ui_manager.elements[parent_idx].container.rect[INNER_RECT].y;


		}
		
	}
	Ui_Element ui{};
	ui.parent_idx = parent_idx;
	ui.type = UI_ICON;
	ui.icon.position = position;


	ui.icon.rect.x = position.x;
	ui.icon.rect.y = position.y;
	ui.icon.rect.w = position.x + (texture_rect.w * scale);
	ui.icon.rect.h = position.y + (texture_rect.h * scale);



	ui.icon.texture_rect.x = texture_rect.x / texture->width;
	ui.icon.texture_rect.y = texture_rect.y / texture->height;
	ui.icon.texture_rect.w = (texture_rect.x + texture_rect.w) / texture->width;
	ui.icon.texture_rect.h = (texture_rect.y + texture_rect.h) / texture->height;



	ui.icon.texture = *texture;

    glm::vec3 size = glm::vec3(scale, scale, 0.0f);
	push_text_rect(ui.icon.rect.x, ui.icon.rect.y, ui.icon.rect.w, ui.icon.rect.h, 
				ui.icon.texture_rect.x, ui.icon.texture_rect.y, ui.icon.texture_rect.w, ui.icon.texture_rect.h, color,size, 0.0f, NOT_CIRCLE_FLAG);

	ui_manager.elements[ui_manager.element_count] = ui;
    ui_manager.element_count++;


	ui_manager.icon_buffer[ui_manager.icon_count] = ui.icon;
    ui_manager.icon_count++;





}




void ui_icon_end()
{
	s64 idx = ui_manager.element_count - 1;
	if(ui_manager.elements[idx].type != UI_ICON
	 || ui_manager.elements[idx].type == UI_NIL)
		return;
	

	//ui_manager.row_count = 0;
	ui_manager.element_count--;


}


Ui_List create_list()
{
	Ui_List list{};

	for(u64 idx = 0; idx < STATION_AMOUNT; ++idx)
	{
		list.items[list.item_count] = station_tag_map[idx].name;
		list.is_live_stations[list.item_count] = station_tag_map[idx].is_live;
		list.item_count++;
	}

	return list;
}

// Scroll wheel hook: return this frame's wheel delta (+ = up) from your platform layer.
static float ui_popup_get_wheel_delta()
{
	return ui_manager.events.mouse_wheel_delta;
}

#define POPUP_SCROLLBAR_W    15.0f
#define POPUP_WHEEL_STEP     20.0f



void ui_push_popup_container(const char* tag, Ui_List list, Vec2f position, Vec2f size, float spacing, float scale, u16 visible_rows, bool* is_active, s32* val, Color button_color)
{
	//NOTE: (Dylan) Go based on the color scheme and properties of the main panel it comes from
	Color inner_color = ui_manager.elements[ui_manager.current_panel_idx].panel.color[0];
	Color border_color = ui_manager.elements[ui_manager.current_panel_idx].panel.color[1];
	float border_thickness = ui_manager.elements[ui_manager.current_panel_idx].panel.panel_thickness;
	Temp_Arena scratch = temp_arena_scratch_get(NULL, 0, MB(3));

	Vec2f inner_container_size;
	inner_container_size.x = size.x - 40;
	// fixed row height (was size.y / item_count, which made every item always fit so nothing could scroll)
	inner_container_size.y = (size.y / visible_rows) * 0.85;
	Vec2f button_size;
	button_size.x = inner_container_size.x * 0.15;
	button_size.y = inner_container_size.y * 0.5;
	s32 selected_item = -1;

	// total height of all rows, and how far we can scroll
	float total_ui_element_height = (list.item_count * (inner_container_size.y + spacing)) + spacing;
	float visible_height = size.y - (border_thickness * 2.0f);
	float max_scroll = total_ui_element_height - visible_height;
	if(max_scroll < 0.0f) max_scroll = 0.0f;

	printf("Item count: %u\n", list.item_count);

	if((*is_active))
	{

		ui_manager.active_popup = is_active;

		printf("This pop up is up: %s\n", tag);
		// scroll offset lives in state: x = scroll px, y = dragging (0/1), w = grab offset inside thumb
		Ui_State_View scroll_state = ui_get_or_set_state("popup_scroll");
		Vec4f* scroll = scroll_state.saved_rect;

		ui_container_init("popup", position, size, inner_color, border_color, border_thickness, UI_CONTAINER_POPUP_FLAG);

		// actual rect of the popup (row alignment can override `position`)
		Vec4f popup_rect = ui_manager.elements[ui_manager.element_count - 1].container.rect[BORDER_RECT];

		// scrollbar geometry
		float track_x0 = popup_rect.w - border_thickness - POPUP_SCROLLBAR_W - 2.0f;
		float track_x1 = track_x0 + POPUP_SCROLLBAR_W;
		float track_top = popup_rect.y + border_thickness;
		float track_h = (popup_rect.h - popup_rect.y) - (border_thickness * 2.0f);

		float thumb_h = track_h * (visible_height / total_ui_element_height);
		if(thumb_h < 20.0f) thumb_h = 20.0f;
		if(thumb_h > track_h) thumb_h = track_h;
		float thumb_travel = track_h - thumb_h;

		// wheel (only while hovering the popup)
		if(is_mouse_in_rect(popup_rect))
		{
			scroll->x -= ui_popup_get_wheel_delta() * POPUP_WHEEL_STEP;
		}

		

		// thumb drag
		float thumb_y = track_top + (max_scroll > 0.0f ? (scroll->x / max_scroll) * thumb_travel : 0.0f);
		Vec4f thumb_rect = { track_x0, thumb_y, track_x1, thumb_y + thumb_h };

		if(ui_manager.events.mouse_click)
		{
			if(scroll->y == 0.0f && is_mouse_in_rect(thumb_rect))
			{
				scroll->y = 1.0f;
				scroll->w = ui_manager.events.mouse_pos.y - thumb_y;
			}
			if(scroll->y == 1.0f && thumb_travel > 0.0f)
			{
				float new_thumb_y = ui_manager.events.mouse_pos.y - scroll->w;
				scroll->x = ((new_thumb_y - track_top) / thumb_travel) * max_scroll;
			}
		}else{
			scroll->y = 0.0f;
		}

		if(scroll->x < 0.0f) scroll->x = 0.0f;
		if(scroll->x > max_scroll) scroll->x = max_scroll;
		

		for(u64 idx = 0; idx < list.item_count; ++idx)
		{

			Vec2f container_pos;
			container_pos.x = 5;
			container_pos.y = (idx * (inner_container_size.y + spacing)) + spacing - scroll->x;

			// no scissor in the batched ui, so cull rows that aren't fully inside the popup
			if(container_pos.y < 0.0f)
				continue;
			if(container_pos.y + inner_container_size.y > visible_height)
				break;

			String16 label = string16_lit_fmt(scratch.arena, (char*)"container %u", idx);

			printf("Label: %s, pos.y -> %f, size.y -> %f\n", (char*)label.string_data, container_pos.y, size.y);

			ui_container_init((char*)label.string_data, (Vec2f){container_pos.x, container_pos.y}, inner_container_size, inner_color, border_color, border_thickness * 0.85, UI_NIL_FLAG);	
				label = string16_lit_fmt(scratch.arena, (char*)"button %ul", idx);
				bool row_clicked = ui_push_button((char*)label.string_data,(Vec2f){(inner_container_size.x - button_size.x) - 15.0f, 1.0}, button_size,  button_color, UI_COLOR_WHITE, UI_NIL_FLAG, 0.0);
					ui_push_text("Select", (Vec2f){8.5f,0}, scale, UI_COLOR_SUB_TEXT, UI_NIL_FLAG);
					ui_text_end();
				if(row_clicked && scroll->y == 0.0f)
				{
					(*is_active) = false;
					scroll->x = 0.0f;
					if((*val) != idx)
					{
						(*val) = (s32)idx;
					}
				}				

				ui_button_end();
				
				if(list.is_live_stations[idx])
				{
					ui_push_icon(&ui_manager.active_icon, UI_ICON_DOT_RECT, (Vec2f){0,0}, 0.5, UI_NIL_FLAG, UI_COLOR_LIGHT_GREEN);
					ui_icon_end();
				}else{

					ui_push_icon(&ui_manager.active_icon, UI_ICON_DOT_RECT, (Vec2f){0.f,0.f}, 0.5f, UI_NIL_FLAG, UI_COLOR_GRAY);
					ui_icon_end();

				}
				label = string16_lit_fmt(scratch.arena, (char*)"text %u", idx);
				ui_push_text((char*)list.items[idx].string_data, (Vec2f){(inner_container_size.x * 0.25f), 1.0f}, scale, UI_COLOR_MAIN_TEXT, UI_NIL_FLAG);
				ui_text_end();
				
			ui_container_end();
		}

		// scrollbar (pushed after the rows so it draws on top), only if there's something to scroll
		
		if(max_scroll > 0.0f)
		{
			thumb_y = track_top + (scroll->x / max_scroll) * thumb_travel;
			Color track_color = (Color){ border_color.x * 0.5f, border_color.y * 0.5f, border_color.w * 0.5f, border_color.h };

			push_rect(track_x0 - 0.50f, track_top, track_x1 + 0.25f, track_top + track_h,
					  track_color, glm::vec3(POPUP_SCROLLBAR_W, track_h, 0.0f), 0.0f, NOT_CIRCLE_FLAG);
		
			push_rect(track_x0, thumb_y, track_x1, thumb_y + thumb_h,
					  button_color, glm::vec3(POPUP_SCROLLBAR_W, thumb_h, 0.0f), 0.0f, NOT_CIRCLE_FLAG);
		}

		if(!(*is_active) && ui_manager.active_popup == is_active)
		{
			ui_manager.active_popup = NULL;
		}
		ui_container_end();

	}else if(ui_manager.active_popup == is_active)
	{
		ui_manager.active_popup = NULL;
	}



	temp_arena_scratch_end(scratch);

}


void ui_render()
{
    GLboolean depth_was_on = glIsEnabled(GL_DEPTH_TEST);
    GLboolean cull_was_on  = glIsEnabled(GL_CULL_FACE);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    if (ui_manager.vertex_count > 0)
    {
        glBindVertexArray(ui_manager.graphics.quad_vao);
        glBindBuffer(GL_ARRAY_BUFFER, ui_manager.graphics.quad_vbo);
        glBufferSubData(GL_ARRAY_BUFFER, 0,
                        ui_manager.vertex_count * sizeof(Vertex),
                        ui_manager.vertex_buffer);

        use(&ui_manager.graphics.ui_shader);
        set_matrix4(&ui_manager.graphics.ui_shader, "projection",
                    ui_manager.graphics.projection2d);
		set_int(&ui_manager.graphics.ui_shader, "is_texture",
                0);


		/*set_vec2f(&ui_manager.graphics.ui_shader, "u_resolution",
                    (glm::vec2){(float)(*ui_manager.window_width), (float)(*ui_manager.window_height)});*/



        glDrawArrays(GL_TRIANGLES, 0, (GLsizei)ui_manager.vertex_count);
        glBindVertexArray(0);
    }
	if(ui_manager.icon_vertex_count > 0)
	{
		glBindVertexArray(ui_manager.graphics.quad_vao);
        glBindBuffer(GL_ARRAY_BUFFER, ui_manager.graphics.quad_vbo);
        glBufferSubData(GL_ARRAY_BUFFER, 0,
                        ui_manager.icon_vertex_count * sizeof(Vertex),
                        ui_manager.icon_vertex_buffer);

        use(&ui_manager.graphics.ui_shader);
		set_matrix4(&ui_manager.graphics.ui_shader, "projection",
                    ui_manager.graphics.projection2d);
	/*	set_int(&ui_manager.graphics.ui_shader, "u_texture",
                0);*/
		set_int(&ui_manager.graphics.ui_shader, "is_texture",
                1);

		glActiveTexture(GL_TEXTURE0);
		for(u64 idx = 0; idx < ui_manager.icon_count; ++idx)
		{
			glBindTexture(GL_TEXTURE_2D, ui_manager.icon_buffer[idx].texture.texture_id);
			glDrawArrays(GL_TRIANGLES, idx * 6, 6);
		}

		glBindVertexArray(0);

		/*set_vec2f(&ui_manager.graphics.ui_shader, "u_resolution",
                    (glm::vec2){(float)(*ui_manager.window_width), (float)(*ui_manager.window_height)});*/




	}
	ui_manager.bold_text_renderer.projection = ui_manager.text_renderer.projection;

    for (u64 idx = 0; idx < ui_manager.text_count; ++idx)
    {
		#ifdef WIN32_PLATFORM_ENABLED
		if(ui_manager.text[idx].text_flags & UI_TEXT_RENDER_BOLD_FLAG)
		{
			render_text(&ui_manager.bold_text_renderer,
                    (const u8*)ui_manager.text[idx].text,
                    ui_manager.text[idx].pos.x,
                    ui_manager.text[idx].pos.y,
                    ui_manager.text[idx].scale,
                    ui_manager.text[idx].color);

		}else{
		render_text(&ui_manager.text_renderer,
                    (const u8*)ui_manager.text[idx].text,
                    ui_manager.text[idx].pos.x,
                    ui_manager.text[idx].pos.y,
                    ui_manager.text[idx].scale,
                    ui_manager.text[idx].color);
		}
		#else
		render_text(&ui_manager.text_renderer,
                    (const u8*)ui_manager.text[idx].text,
                    ui_manager.text[idx].pos.x,
                    ui_manager.text[idx].pos.y,
                    ui_manager.text[idx].scale,
                    ui_manager.text[idx].color);

		#endif

        
    }

    if (depth_was_on) glEnable(GL_DEPTH_TEST); else glDisable(GL_DEPTH_TEST);
    if (cull_was_on)  glEnable(GL_CULL_FACE);  else glDisable(GL_CULL_FACE);

    ui_manager.text_count   = 0;
    ui_manager.vertex_count = 0;
    ui_manager.element_count = 0;
	ui_manager.panel_count = 0;
	ui_manager.row_count = 0;
	ui_manager.icon_count = 0;
	ui_manager.icon_vertex_count = 0;
	ui_manager.current_panel_idx = 0;
	ui_manager.row_data.item_count = 0;
}




void ui_flush()
{
//	ui_manager.vertex_count = 0;
//	ui_manager.element_count = 0;
//	ui_manager.events.state.state_count = 0;

}


