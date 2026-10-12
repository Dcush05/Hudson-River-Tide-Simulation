#include "app.h"
#include "glm/ext/matrix_clip_space.hpp"
#include "graphics/Graphics.hpp"
#include "graphics/Ui.hpp"
#include "platform/platform.h"
#include "graphics/graphics.hpp"
#include "platform/platform_events.h"
#include "graphics/screen.hpp"
#include "platform/platform_win32.h"
#include "utils.h"
#include <cstdint>
#include <cstdlib>



#define VERSION "0.0.1"
App* app = nullptr;

Screen_Manager screen_manager{};
Graphics graphics;


//GLuint vao, vbo, ebo;

Application_Loop_Callback_Func_Handle application_loop()
{
	uint32_t current_window_width = app->get_platform()->platform_handle.platform_window.width;
	uint32_t current_window_height = app->get_platform()->platform_handle.platform_window.height;
	float current_rotation_x = 0.0f;
	float current_rotation_y =  0.0f;
	static float test = 0.0;
	test += 0.25;
	s32 value = 0;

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

			ui_manager.text_renderer.projection = glm::ortho(0.0f, (float)current_window_width, (float)current_window_height, 0.0f, -1.0f, 1.0f);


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
			current_rotation_x += 0.5f;
			screen_manager.screens[STATION_THE_BATTERY].object.rotation.x += current_rotation_x;
			screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].object.rotation.x += current_rotation_x;
		//	graphics->camera->RotateVertical(current_rotation_y, 0.16f);

	
		}

		if(platform_event_key_handle(app->get_platform(), KEY_S, KEY_PRESSED))
		{
			current_rotation_x -= 0.50f;
			screen_manager.screens[STATION_THE_BATTERY].object.rotation.x += current_rotation_x;
			screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].object.rotation.x += current_rotation_x;
		//	graphics->camera->RotateVertical(current_rotation_y, 0.16f);



		}

		if(platform_event_key_handle(app->get_platform(), KEY_Q, KEY_PRESSED))
		{
			screen_decrement_time(&screen_manager.screens[STATION_THE_BATTERY], 1);
			Station station = screen_manager.screens[STATION_THE_BATTERY].station;
			printf("The Battery NY\n");
			printf("New time: %s, New water level: %f, last water level: %f\n", station.levels[screen_manager.screens[STATION_THE_BATTERY].current_water_level_idx].time.c_str(),
			screen_manager.screens[STATION_THE_BATTERY].current_height, screen_manager.screens[STATION_THE_BATTERY].last_height);

			screen_decrement_time(&screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR], 1);
			station = screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].station;

			printf("Turkey point NY\n");
			printf("New time: %s, New water level: %f, last water level: %f\n", station.levels[screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].current_water_level_idx].time.c_str(),
			screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].current_height, screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].last_height);
		}

		if(platform_event_key_handle(app->get_platform(), KEY_E, KEY_PRESSED))
		{

			screen_increment_time(&screen_manager.screens[STATION_THE_BATTERY], 1);
			Station station = screen_manager.screens[STATION_THE_BATTERY].station;

			printf("The Battery NY\n");
			printf("New time: %s, New water level: %f, last water level: %f\n", station.levels[screen_manager.screens[STATION_THE_BATTERY].current_water_level_idx].time.c_str(),
			screen_manager.screens[STATION_THE_BATTERY].current_height, screen_manager.screens[STATION_THE_BATTERY].last_height);
			screen_increment_time(&screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR], 1);
			station = screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].station;

			printf("Turkey point NY\n");
			printf("New time: %s, New water level: %f, last water level: %f\n", station.levels[screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].current_water_level_idx].time.c_str(),
			screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].current_height, screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].last_height);

		}
		ui_events(app->get_platform());
		platform_event_end(app->get_platform());
	}


	/*if(ui_manager.events.mouse_click)
	{
		printf("Mouse has been clicked\n");
	}else{

		printf("Mouse has not been clicked\n");
	}*/
	

	platform_start_window(app->get_platform());
	glClearColor(0.0, 0.0,0,1.0);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glViewport(0, 0, current_window_width, current_window_height);
	ui_manager.graphics.projection = glm::ortho(0.0f, (float)current_window_width, (float)current_window_height, 0.0f, -1.0f, 1.0f);
	float panel_w = (float)current_window_width - 15;
	float panel_h = (float)current_window_height / 2 - 38.0f;
	float sx = panel_w / 785.0f;
	float sy = panel_h / 262.0f;
	float st = sx < sy ? sx : sy;
	ui_init_panel("Control panel", (Vec2f){
	0, (float)current_window_height - (((float) current_window_height / 2) - 40.0f)
}, (Vec2f){(float)current_window_width - 15, (float)current_window_height / 2 - 38.0f}, 10.0f, UI_COLOR_GRAY);

		Temp_Arena scratch = temp_arena_scratch_get(NULL, 0, sizeof(String8) * 300);
		value = ui_push_slider("slider1", (Vec2f){100 * sx, 100 * sy}, (Vec2f){565 * sx, 50 * sy},(Color){UI_COLOR_LIGHT_BLUE}, (Vec2i){0, (int)screen_manager.max_water_level_count}, UI_SLIDER_AT_START_FLAG);
		ui_slider_end();

		String8 txt = string8_lit_fmt(scratch.arena, "Current Timestamp: %s",
										  screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].station.levels[value].time.c_str());
		ui_push_text((char*)txt.string_data, (Vec2f){100 * sx, 75 * sy}, 1.0f * st, UI_COLOR_BLACK);
		ui_text_end();


		txt = string8_lit_fmt(scratch.arena, "Location(Left): %s", screen_manager.screens[STATION_THE_BATTERY].tag.name.c_str());
		ui_push_text((char*)txt.string_data, (Vec2f){100 * sx, 150 * sy}, 0.5f * st, UI_COLOR_BLACK);
		ui_text_end();

		txt = string8_lit_fmt(scratch.arena, "Water level: %.3f", screen_manager.screens[STATION_THE_BATTERY].station.levels[value].value);
		ui_push_text((char*)txt.string_data, (Vec2f){100 * sx, 165 * sy}, 0.5f * st, UI_COLOR_BLACK);
		ui_text_end();
		


		txt = string8_lit_fmt(scratch.arena, "Location(Right): %s", screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].tag.name.c_str());
		ui_push_text((char*)txt.string_data, (Vec2f){450 * sx, 150 * sy}, 0.5f * st, UI_COLOR_BLACK);
		ui_text_end();
		
		txt = string8_lit_fmt(scratch.arena, "Water level: %.3f", screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].station.levels[value].value);
		ui_push_text((char*)txt.string_data, (Vec2f){450 * sx, 164 * sy}, 0.5f * st, UI_COLOR_BLACK);
		ui_text_end();


		ui_push_text((char*)"Work in progress! Does not represent the final look of the product."
							" Version: "
							VERSION,(Vec2f){10 * sx, 225 * sy}, 0.60f * st, UI_COLOR_RED);
		ui_text_end();

		


		

		

	/*	if(ui_push_button("button1", (Vec2f){0, 0}, (Vec2f){64,64}, (Color){UI_COLOR_LIGHT_BLUE}))
		{
			printf("Current val is : %d!\n", value);
		}*/
		ui_button_end();


	ui_panel_end();
	ui_render();
	temp_arena_scratch_end(scratch);
	//	graphics_update(&graphics);
//	graphics_render(&graphics);
	screen_manager_update(&screen_manager, value, 0.16f);
    screen_manager_render(&screen_manager, &graphics, current_window_width, current_window_height);

	ui_flush();

	platform_end_window(app->get_platform());
		
	
}

entry_point
{

	app = new App(application_loop);
	if(!platform_win32_have_received_connection(&app->get_platform()->platform_handle))
	{

		fprintf(stderr, "Connection has failed\n");
		exit(EXIT_FAILURE); 
		//TODO: for now we just exit, but later
		// we should plan on doing a loop that checks for an available connection every couple seconds 
		
	}
	//graphics = new Graphics(app->get_platform()->platform_handle.platform_window.width, app->get_platform()->platform_handle.platform_window.height);
	graphics_init(&graphics, app->get_platform()->platform_handle.platform_window.width, app->get_platform()->platform_handle.platform_window.height);
	//graphics_setup(&graphics);
	/*Station test = noaa::get_water_levels();
	printf("Size of levels: %zu\n", test.levels.size());

	for(u64 idx = 0; idx < test.levels.size(); ++idx)
	{
		printf("Timestamps: %s\n", test.levels[idx].time.c_str());
	}
	printf("Test: %f", test.latitude);*/
	ui_manager_init(&app->get_platform()->platform_handle.platform_window.width, &app->get_platform()->platform_handle.platform_window.height);
	screen_manager_init(&screen_manager,app->get_platform()->platform_handle.platform_window.width, app->get_platform()->platform_handle.platform_window.height);
	
	app->run();
	delete app;
	app = nullptr;

	return 0;
}



