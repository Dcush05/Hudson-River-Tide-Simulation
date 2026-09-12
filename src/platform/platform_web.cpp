#include "platform_web.h"
#include <cassert>

void window_initialize_web(Window_Web* window, const char* window_name, uint64_t window_flags, uint32_t x, uint32_t y, uint32_t w, uint32_t h, bool enable_vsync)
{

	window->window_name = window_name;
	window->window_handle = SDL_CreateWindow(window->window_name.c_str(), x,y,w,h, window_flags);
	window->enable_vsync = enable_vsync;

	if(SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		fprintf(stderr, "Unable to initialize SDL: %s", SDL_GetError());
	//	assert(1, "FAILED!");
	}

	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);

	window->gl_context = SDL_GL_CreateContext(window->window_handle);
	SDL_GL_SetSwapInterval(window->enable_vsync);


}

void window_set_vsync(Window_Web* window, bool enable_vsync)
{
	window->enable_vsync = enable_vsync;
	SDL_GL_SetSwapInterval(window->enable_vsync);

}

void window_start(Window_Web* window)
{
	SDL_GL_MakeCurrent(window->window_handle, window->gl_context);
}

void window_end(Window_Web* window)
{
	SDL_GL_SwapWindow(window->window_handle);
}

void window_destroy(Window_Web* window)
{
	SDL_DestroyWindow(window->window_handle);
	SDL_Quit();
}
