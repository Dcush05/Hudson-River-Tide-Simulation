#include "app.h"
#include "graphics/Graphics.hpp"
#include "platform/platform.h"
#include "graphics/graphics.hpp"
#include "platform/platform_events.h"
#include <cstdint>


App* app = nullptr;
Graphics graphics;


//GLuint vao, vbo, ebo;

Application_Loop_Callback_Func_Handle application_loop()
{
	uint32_t current_window_width = app->get_platform()->platform_handle.platform_window.width;
	uint32_t current_window_height = app->get_platform()->platform_handle.platform_window.height;
	float current_rotation_x = 0.0f;
	float current_rotation_y = 0.0f;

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
		//	glm::vec3 current_rotation = graphics->water->get_rotation();
		//	current_rotation.x -= 0.02f;
		//	graphics->water->set_rotation(current_rotation);
			current_rotation_x -= 0.02f;
		//	graphics->camera->RotateHorizontal(current_rotation_x, 0.16f);
		//	printf("HELLO PRESSING A\n");
		}
		if(platform_event_key_handle(app->get_platform(), KEY_D, KEY_PRESSED))
		{
				
	/*		app->r += 0.05;
			glm::vec3 current_rotation = graphics->water->get_rotation();
			current_rotation.x += 0.02f;
			graphics->water->set_rotation(current_rotation);*/
			current_rotation_x += 0.20f;
		//	graphics->camera->RotateHorizontal(current_rotation_x, 0.16f);


			printf("HELLO PRESSING D\n");
		}

		if(platform_event_key_handle(app->get_platform(), KEY_W, KEY_PRESSED))
		{
			current_rotation_y += 0.20f;
			graphics.object.rotation.x += current_rotation_y;
		//	graphics->camera->RotateVertical(current_rotation_y, 0.16f);

	
		}

		if(platform_event_key_handle(app->get_platform(), KEY_S, KEY_PRESSED))
		{
			current_rotation_y -= 0.20f;
			graphics.object.rotation.x += current_rotation_y;
		//	graphics->camera->RotateVertical(current_rotation_y, 0.16f);



		}
		platform_event_end(app->get_platform());
	}
	

	platform_start_window(app->get_platform());
	glViewport(0, 0, current_window_width, current_window_height);
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glClearColor(0.0, 0.0,0,1.0);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	


	graphics_update(&graphics);
	graphics_render(&graphics);
	platform_end_window(app->get_platform());
		
	
}

entry_point
{

	app = new App(application_loop);
	//graphics = new Graphics(app->get_platform()->platform_handle.platform_window.width, app->get_platform()->platform_handle.platform_window.height);
	graphics_init(&graphics, app->get_platform()->platform_handle.platform_window.width, app->get_platform()->platform_handle.platform_window.height);
	graphics_setup(&graphics);
	app->run();
	delete app;
	app = nullptr;

	return 0;
}



