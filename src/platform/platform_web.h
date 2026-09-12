#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <cstdint>
#include <string>
#include <emscripten.h>



typedef SDL_GLContext GL_Context_Handle;
typedef SDL_Window* Window_Handle;



#define entry_point int main(int argc, char* argv[])

struct Window_Web
{
	std::string window_name;
	Window_Handle window_handle;
	GL_Context_Handle gl_context;
	uint32_t x,y,w,h;
	uint32_t client_width, client_height;
	bool is_window_open;
	bool enable_vsync;
};


void window_initialize_web(Window_Web* window, const char* window_name, uint64_t winow_flags, uint32_t x, uint32_t y, uint32_t w, uint32_t h, bool enable_vsync);
void window_set_vsync(Window_Web* window, bool enable_vsync);
void window_start(Window_Web* window);
void window_end(Window_Web* window);
void window_destroy(Window_Web* window);



struct Platform_Web
{
	Window_Web platform_window;
};









