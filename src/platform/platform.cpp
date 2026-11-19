#include "platform.h"
#include "platform_win32.h"
#include <winuser.h>


void platform_window_initialize(Platform* platform, Application_Loop_Callback loop_callback)
{
	#ifdef _WIN32
		//TODO:(Dylan): Too lazy but in the future Properly have the window centered  
		window_initialize_win32(&platform->platform_handle.platform_window, "Hudson River Tide Simulation", 0,0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics
						  (SM_CYSCREEN),true, 
						  platform->platform_handle.h_instance);

	event_initialize(&platform->platform_handle.platform_event);
	#elif __EMSCRIPTEN__
		window_initialize_web(&platform->platform_handle.platform_window, "Hudson River Tide Simulation", SDL_WINDOW_RESIZABLE | SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL, SDL_WINDOWPOS_CENTERED, 
						SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, true);

		event_initialize(&platform->platform_handle.platform_event);
	#endif	


	platform->loop = loop_callback;
}

void platform_window_set_vsync(Platform* platform, bool enable_vsync)
{
	window_set_vsync(&platform->platform_handle.platform_window, enable_vsync);
}

void platform_run_application_loop(Platform* platform)
{
	#if defined(_WIN32) && !defined(__EMSCRIPTEN__)
		while(platform->platform_handle.platform_window.is_window_open)
		{
			//platform_start_window(platform);	
			platform->loop();
			//platform_end_window(platform);
		}
	
	#elif defined(WEB_PLATFORM_ENABLED)

	//	platform_start_window(platform);	
		emscripten_set_main_loop(platform->loop, 0, 1);
	#endif	
	
	
}
void platform_start_window(Platform* platform)
{
	window_start(&platform->platform_handle.platform_window);

}
void platform_end_window(Platform* platform)
{
	window_end(&platform->platform_handle.platform_window);

}
void platform_destroy_window(Platform* platform)
{
	window_destroy(&platform->platform_handle.platform_window);
}


int platform_event_poll(Platform* platform)
{
	return event_poll(&platform->platform_handle.platform_event);
}

bool platform_event_window_dispatch(Platform* platform, Event_State state)
{
	return event_window_dispatch(&platform->platform_handle.platform_event, state);
}

bool platform_event_key_handle(Platform* platform, Event_Key_Type type, Event_State state)
{
	return event_key_handle(&platform->platform_handle.platform_event, type, state);
} 

void platform_event_end(Platform* platform)
{
	event_end(&platform->platform_handle.platform_event);
}



Language_ID_Type platform_get_language()
{

	#ifdef WIN32_PLATFORM_ENABLED
		return platform_win32_get_language();
	#else
		return platform_web_get_language();
	#endif
}


String16 platform_get_time(Arena* arena)
{
	#ifdef WIN32_PLATFORM_ENABLED
		return platform_win32_get_time(arena);
	#else
		fprintf(stderr, "Function not implemented\n");
		return STR16_LIT("Function not implemented for non win32 programs");
	#endif


}

float platform_get_delta_time(Platform* platform)
{
	#ifdef WIN32_PLATFORM_ENABLED
		return platform_win32_get_delta_time(&platform->platform_handle);
	#else
		fprintf(stderr, "Function not implemented\n");
		return 0.16;
	#endif


}
float platform_get_fps(Platform* platform)
{
	#ifdef WIN32_PLATFORM_ENABLED
		return platform_win32_get_fps(&platform->platform_handle);
	#else
		fprintf(stderr, "Function not implemented\n");
		return 1234.5678f;
	#endif


}
