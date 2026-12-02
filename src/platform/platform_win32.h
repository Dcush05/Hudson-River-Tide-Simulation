#pragma once

#include "platform_language.h"
#include <cstdint>
#include <string>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wininet.h>
#pragma comment(lib, "wininet.lib")
#include <glad/glad_wgl.h>
#include "platform_events.h"
#include "../utils.h"
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*NOTE:(Dylan): Platform layer abstractions for window handling, thread handling, file handling and network handling + anything that is specifc
 * for win32 operating systems.*/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")


//NOTE(Dylan): Window based typedefs
typedef HWND Window_Handle;
typedef HGLRC GL_Context_Handle;
typedef HDC Device_Context;	
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

//NOTE(Dylan): Window-Events based typedefs
typedef MSG Event_Handle;

#define entry_point int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow)


struct global_win32_event_state
{
	b32 window_resize;
	b32 lmouse_pressed;
	b32 lmouse_released;
	b32 rmouse_pressed;
	b32 rmouse_released;
	Vec2i mouse_pos;
	int mouse_wheel_delta;
};

static global_win32_event_state global_events;


struct Window_Win32
{

	std::string window_name;
	LARGE_INTEGER start_time;
	LARGE_INTEGER end_time;
	LARGE_INTEGER frequency;
//		QueryPerformanceCounter(&start);
	Window_Handle window_handle;
	GL_Context_Handle gl_context;
	Device_Context device_context;
	uint32_t x,y,width,height;
	uint32_t client_width, client_height;
	float delta_time;
	s32 frame_count;
	float fps;
	float fps_timer;
	bool is_window_open;
	bool enable_vsync;
};


void window_initialize_win32(Window_Win32* window, const char* window_name, uint32_t x, uint32_t y, uint32_t w, uint32_t h, bool enable_vsync, HINSTANCE instance);
void window_set_vsync(Window_Win32* window, bool enable_vsync);
uint32_t window_get_current_width(Window_Win32* window);
uint32_t window_get_current_height(Window_Win32* window);
void window_start(Window_Win32* window);
void window_end(Window_Win32* window);
void window_destroy(Window_Win32* window);


struct Event_Win32
{
	
	Event_Key keys[Event_Key_Type::KEY_AMOUNT];
	Event_Handle event_handle;
	int mouse_pos_x, mouse_pos_y; //TODO: (Dylan) When the math utility libaries are created make sure to replace this code with a vector
	int mouse_delta_x, mouse_delta_y;
	int mouse_wheel_delta;
};


void event_initialize(Event_Win32* event);
int event_poll(Event_Win32* event);
bool event_window_dispatch(Event_Win32* event, Event_State state);
bool event_key_handle(Event_Win32* event, Event_Key_Type type, Event_State state);
int event_state_translate(Event_State state);
int event_key_translate(Event_Key_Type key);
void event_mouse_movement(Event_Win32* event);
int event_get_mouse_wheel_delta(Event_Win32* event);
void event_end(Event_Win32* event);



struct Platform_Win32
{
	
	Window_Win32 platform_window;
	Event_Win32 platform_event;
	HINSTANCE h_instance;
	HINSTANCE h_prev_instance;
	PSTR lp_cmd_line;
	int cmd_show;
	u16 is_connected;
	Language_ID_Type default_language;
	
};



float platform_win32_get_delta_time(Platform_Win32* platform);
float platform_win32_get_fps(Platform_Win32* platform);

bool platform_win32_have_received_connection(Platform_Win32* platform);
Network_Request_Status make_network_request(String8* url, std::string* response);

Language_ID_Type platform_win32_get_language();

String16 platform_win32_get_time(Arena* arena);








