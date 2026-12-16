#pragma once

#include "platform/platform.h"
#include "platform/platform_events.h"
#include "utils.h"
#include "graphics/screen.hpp"


class App
{
	public:
		
		float r{};
		float g{};
		float b{};	
		Arena global_app_arena;
		App(Application_Loop_Callback app_loop)
		{
			global_app_arena = arena_alloc(MB(256));
			platform_window_initialize(&_platform, app_loop);
			//platform_win32_get_language();
		}

		~App() 
		{  
			
			arena_free(&global_app_arena);
			platform_destroy_window(&_platform);  
		}


		App(const App&) = delete;
	    App& operator=(const App&) = delete;

		App(App&& other) noexcept = default;
		App& operator=(App&& other) noexcept = default;

		void run()
		{
		/*	while(event_poll(&_platform.platform_handle.platform_event))
			{
				event_end(&_platform.platform_handle.platform_event);
			}*/

			printf("Before run loop");
			platform_run_application_loop(&_platform);
		}

		Platform* get_platform() { return &_platform; }



	private:


	Platform _platform{};

};




