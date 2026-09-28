#include "app.h"
#include "platform/platform.h"
#include "graphics/graphics.hpp"
#include "platform/platform_events.h"
#include "platform/platform_win32.h"
#include <cstdint>


App* app = nullptr;
Graphics* graphics = nullptr;

//GLuint vao, vbo, ebo;

Application_Loop_Callback_Func_Handle application_loop()
{
	uint32_t current_window_width = app->get_platform()->platform_handle.platform_window.width;
	uint32_t current_window_height = app->get_platform()->platform_handle.platform_window.height;

	while(platform_event_poll(app->get_platform()))
	{
		if(platform_event_window_dispatch(app->get_platform(), SYS_QUIT))
		{
			app->get_platform()->platform_handle.platform_window.is_window_open = false;
			#if defined(__EMSCRIPTEN__)
				emscripten_cancel_main_loop();
			#endif
		}
		if(platform_event_window_dispatch(app->get_platform(), SYS_RESIZE))
		{
			current_window_width = window_get_current_width(&app->get_platform()->platform_handle.platform_window);	
			current_window_height = window_get_current_height(&app->get_platform()->platform_handle.platform_window);	
		}


		if(platform_event_key_handle(app->get_platform(), KEY_A, KEY_PRESSED))
		{
			glm::vec3 current_rotation = graphics->water->get_rotation();
			current_rotation.x -= 0.02f;
			graphics->water->set_rotation(current_rotation);
			printf("HELLO PRESSING A\n");
		}
		if(platform_event_key_handle(app->get_platform(), KEY_D, KEY_PRESSED))
		{
				
			app->r += 0.05;
			glm::vec3 current_rotation = graphics->water->get_rotation();
			current_rotation.x += 0.02f;
			graphics->water->set_rotation(current_rotation);

			printf("HELLO PRESSING D\n");
		}
		platform_event_end(app->get_platform());
	}
	

	platform_start_window(app->get_platform());
	glViewport(0, 0, current_window_width, current_window_height);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);
	glClearColor(0.0, 0.0,0,1.0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	


	graphics->update(0.16f, 10.0f);
	graphics->render_sim();
	platform_end_window(app->get_platform());
		
	
}

entry_point
{

	app = new App(application_loop);
	graphics = new Graphics(app->get_platform()->platform_handle.platform_window.width, app->get_platform()->platform_handle.platform_window.height);
	app->run();
	delete app;
	app = nullptr;

	return 0;
}



