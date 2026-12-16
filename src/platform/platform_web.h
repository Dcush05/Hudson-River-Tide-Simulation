#pragma once

#include <SDL2/SDL.h>
#include <glad/glad.h>
#include <cstdint>
#include <string>
#include "../utils.h"
#include "platform_events.h"
#include "platform_language.h"
#include <emscripten.h>


typedef SDL_GLContext GL_Context_Handle;
typedef SDL_Window* Window_Handle;


typedef SDL_Event Event_Handle;

#define entry_point int main(int argc, char* argv[])

struct Window_Web
{
	std::string window_name;
	Window_Handle window_handle;
	GL_Context_Handle gl_context;
	s32 x,y,width,height;
	u32 client_width, client_height;
	float delta_time;
	bool is_window_open;
	bool enable_vsync;
};


void window_initialize_web(Window_Web* window, const char* window_name, uint64_t window_flags, uint32_t x, uint32_t y, uint32_t w, uint32_t h, bool enable_vsync);
u32 window_get_current_width(Window_Web* window);
u32 window_get_current_height(Window_Web* window);
void window_set_vsync(Window_Web* window, bool enable_vsync);
void window_start(Window_Web* window);
void window_end(Window_Web* window);
void window_destroy(Window_Web* window);


struct Event_Web
{
	Event_Key keys[Event_Key_Type::KEY_AMOUNT];
	Event_Handle event_handle;
	s32 mouse_pos_x, mouse_pos_y; 
	s32 mouse_delta_x, mouse_delta_y;
	s32 mouse_wheel_delta;
	
};

void event_initialize(Event_Web* event);
int event_poll(Event_Web* event);
bool event_window_dispatch(Event_Web* event, Event_State state);
bool event_key_handle(Event_Web* event, Event_Key_Type type, Event_State state);
int event_state_translate(Event_State state);
int event_key_translate(Event_Key_Type key);
bool event_mouse_movement(Event_Web* event);
int event_get_mouse_wheel_delta(Event_Web* event);
void event_end(Event_Web* event);



struct Platform_Web
{
	Window_Web platform_window;
	Event_Web platform_event;
};


Network_Request_Status make_network_request(String8* url, std::string* response);
String16 platform_web_get_time(Arena* arena);
Language_ID_Type platform_web_get_language();







