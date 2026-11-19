#include "app.h"
#include "glm/ext/matrix_clip_space.hpp"
#include "graphics/Graphics.hpp"
#include "graphics/Ui.hpp"
#include "language_table.hpp"
#include "platform/platform.h"
#include "graphics/graphics.hpp"
#include "platform/platform_events.h"
#include "graphics/screen.hpp"
#include "utils.h"
#include "config.h"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <sys/stat.h>
#define	SLIDER_SUB_TEXT_COUNT 4 
App* app = nullptr;

Screen_Manager screen_manager{};
Graphics graphics;
Language_Text_Manager text_manager;
uint32_t current_window_width = 0;

s64 value = 0;
s64 current_value = 0;
uint32_t current_window_height = 0;

bool toggle_state = true;

bool auto_play = false;
Texture icons_texture;
Application_Loop_Callback_Func_Handle application_loop()
{
	
	float current_rotation_x = 0.0f;
	float current_rotation_y =  0.0f;
	static float test = 0.0;
	test += 0.25;

	s32 last_value = value;
	value = 0;


	if(toggle_state)
	{
		text_manager_change_language(&text_manager, LANGUAGE_TEXT_ENGLISH);	
	}else{

		text_manager_change_language(&text_manager, LANGUAGE_TEXT_SPANISH);	
	}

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
		//	ui_manager.text_renderer.projection = glm::ortho(0.0f, (float)current_window_width, (float)current_window_height, 0.0f, -1.0f, 1.0f);

		}


		if(platform_event_key_handle(app->get_platform(), KEY_A, KEY_PRESSED))
		{
			current_rotation_x -= 0.02f;
		}
		if(platform_event_key_handle(app->get_platform(), KEY_D, KEY_PRESSED))
		{
				
			current_rotation_x += 0.20f;

			printf("HELLO PRESSING D\n");
		}

		if(platform_event_key_handle(app->get_platform(), KEY_W, KEY_PRESSED))
		{
			current_rotation_x += 0.5f;
			screen_manager.screens[STATION_THE_BATTERY].object.rotation.x += current_rotation_x;
			screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].object.rotation.x += current_rotation_x;

		}

		if(platform_event_key_handle(app->get_platform(), KEY_S, KEY_PRESSED))
		{
			current_rotation_x -= 0.50f;
			screen_manager.screens[STATION_THE_BATTERY].object.rotation.x += current_rotation_x;
			screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].object.rotation.x += current_rotation_x;

		}

		if(platform_event_key_handle(app->get_platform(), KEY_Q, KEY_PRESSED))
		{
			
			text_manager_change_language(&text_manager, LANGUAGE_TEXT_ENGLISH);
			/*screen_decrement_time(&screen_manager.screens[STATION_THE_BATTERY], 1);
			Station station = screen_manager.screens[STATION_THE_BATTERY].station;
			printf("The Battery NY\n");
			printf("New time: %s, New water level: %f, last water level: %f\n", station.water_levels.levels[screen_manager.screens[STATION_THE_BATTERY].current_water_level_idx].time.string_data,
			screen_manager.screens[STATION_THE_BATTERY].current_height, screen_manager.screens[STATION_THE_BATTERY].last_height);

			screen_decrement_time(&screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR], 1);
			station = screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].station;

			printf("Turkey point NY\n");
			printf("New time: %s, New water level: %f, last water level: %f\n", station.water_levels.levels[screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].current_water_level_idx].time.string_data,
			screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].current_height, screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].last_height);*/
		}

		if(platform_event_key_handle(app->get_platform(), KEY_E, KEY_PRESSED))
		{

			text_manager_change_language(&text_manager, LANGUAGE_TEXT_SPANISH);

			/*screen_increment_time(&screen_manager.screens[STATION_THE_BATTERY], 1);
			Station station = screen_manager.screens[STATION_THE_BATTERY].station;

			printf("The Battery NY\n");
			printf("New time: %s, New water level: %f, last water level: %f\n", station.water_levels.levels[screen_manager.screens[STATION_THE_BATTERY].current_water_level_idx].time.string_data,
			screen_manager.screens[STATION_THE_BATTERY].current_height, screen_manager.screens[STATION_THE_BATTERY].last_height);
			screen_increment_time(&screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR], 1);
			station = screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].station;

			printf("Turkey point NY\n");
			printf("New time: %s, New water level: %f, last water level: %f\n", station.water_levels.levels[screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].current_water_level_idx].time.string_data,
			screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].current_height, screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].last_height);*/

		}
		platform_event_end(app->get_platform());
	}
	ui_events(app->get_platform());


	

	platform_start_window(app->get_platform());
	glClearColor(0.864f, 0.953f, 1.0f, 1.0f);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glViewport(0, 0, current_window_width, current_window_height);
	//FIX: We dont need to do tis calc every frame - I think
	ui_manager.graphics.projection = glm::ortho(0.0f, (float)current_window_width, (float)current_window_height, 0.0f, -1.0f, 1.0f);
	ui_manager.text_renderer.projection = ui_manager.graphics.projection;

	float time_line_panel_w = ((float)current_window_width * 0.5f) - 5.0f;
	float status_panel_h    = (float)current_window_height * 0.06f;
	float time_line_panel_h = ((float)current_window_height * 0.5f) - status_panel_h - 12.0f;
	float time_line_panel_x = 0.0f;
	float time_line_panel_y = (float)current_window_height * 0.5f;

	float status_panel_w = current_window_width;
	float status_panel_x = time_line_panel_x;
	float status_panel_y = time_line_panel_y + time_line_panel_h + 4.0f;

	float sx = time_line_panel_w / current_window_width;
	float sy = time_line_panel_h / current_window_height;
	float st = sx < sy ? sx : sy;
	float border_thickness = 3.65f;
	static float posx = 0;
	posx += 0.01f;
	ui_init_panel("Control panel", (Vec2f){
	time_line_panel_x, time_line_panel_y }, (Vec2f){(float)time_line_panel_w, time_line_panel_h}, border_thickness, UI_COLOR_PANEL, UI_PANEL_SET_BORDER_FLAG | UI_PANEL_STATIC_FLAG, UI_BORDER_COLOR_PANEL);


	
		ui_row_set(UI_ALIGNMENT_LEFT, (Vec2f){5, 10}, 64, 0.5f);
			String16 row1txt = string16_lit_fmt(&app->global_app_arena, "%s: %s", text_manager_get_text(&text_manager, TEXT_CATEGORY_TIMESTAMP_SLIDER).string_data,
										  screen_manager.screens[STATION_TURKEY_POINT_NEERS_HR].station.water_levels.levels[last_value].time.string_data);

			//TODO: Change to a thicker version of the font
			//Needs to be semi bold
			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_TIME_TRAVEL_PANEL).string_data, (Vec2f){0,0}, st * 2.0f, UI_COLOR_MAIN_TEXT);
			ui_text_end();

			ui_row_set_item_margin(st * 1440.0f);
			ui_push_text((char*)row1txt.string_data, (Vec2f){5,10}, st * 1.8f, UI_COLOR_TEXT_HIGHLIGHT_TIMESTAMP, UI_TEXT_INCLUDE_RECT_FLAG,(Vec2f){290, 32},(Vec2f){10.0f, 0.75}, UI_COLOR_RECT_HIGHLIGHT_TIMESTAMP);
			ui_text_end();
		
		ui_row_end();
		ui_row_set(UI_ALIGNMENT_LEFT, (Vec2f){5, 0}, 64, 0.5f);
			//TODO: Instead of returning the value, just have it has a paramter that requires a pointer 
			value = ui_push_slider("slider1", (Vec2f){5,0}, (Vec2f){(float)time_line_panel_w - 20, 25},(Color){UI_COLOR_LIGHT_BLUE}, (Vec2i){0, (int)screen_manager.max_water_level_count}, auto_play, &current_value,UI_SLIDER_AT_START_FLAG | UI_SLIDER_BOTTOM_SUBTEXT_FLAG);

			for(u64 idx = 0; idx < screen_manager.screens[STATION_THE_BATTERY].timestamp_manager.count; ++idx)
			{
				
				ui_push_text((const char*)screen_manager.screens[STATION_THE_BATTERY].timestamp_manager.timestamp_str[idx].string_data, (Vec2f){0, 0}, st * 2.0f, UI_COLOR_MAIN_TEXT, UI_NIL_FLAG, (Vec2f){256,0});
				ui_text_end();

			}
			
		ui_slider_end();
		
			

		ui_row_end();

		ui_row_set(UI_ALIGNMENT_LEFT, (Vec2f){5, 0}, 64, 0.5f);

			if(ui_push_button("backwards", (Vec2f){5,0}, (Vec2f){64,64}, UI_COLOR_PANEL, UI_BORDER_COLOR_PANEL, UI_NIL_FLAG, 1.8))
			{
				current_value--;
				printf("Current value: %d\n", current_value);

			}
				//TODO:: icon setup in here
				ui_push_icon(&icons_texture, UI_ICON_BACKWARD_RECT, (Vec2f){0,0}, 1.0f, UI_NIL_FLAG, UI_COLOR_BLACK);
				ui_icon_end();
				
			ui_button_end();
			ui_row_set_item_margin(-57);


			String16 play_str = STR16_LIT(" ");	
			if(!auto_play)
			{
				play_str = text_manager_get_text(&text_manager, TEXT_CATEGORY_PLAY);
			}else{

				play_str = text_manager_get_text(&text_manager, TEXT_CATEGORY_STOP);
			}
			//HACK: This makes it so that the button can only b toggled once per click
			static bool play_was_down = false;			
			bool play_is_pressed = ui_push_button("play", (Vec2f){5,0}, (Vec2f){135, 70}, UI_COLOR_PLAY_BUTTON, UI_COLOR_PLAY_BUTTON_SHADOW, UI_BUTTON_BORDER_SHADOWED_FLAG, 10.0f);
			if(play_is_pressed && !play_was_down)
			{
				auto_play = !auto_play;
			}
			play_was_down = play_is_pressed;

			//	ui_push_text((const char*)play_str.string_data, (Vec2f){40,10}, 1.5f, UI_COLOR_WHITE);
			//	ui_text_end();
				
			Vec4f play_pause_src{};
			if(!auto_play)
			{
				play_pause_src = UI_ICON_PLAY_RECT;
			}else{

				play_pause_src = UI_ICON_PAUSE_RECT;
			}

			ui_push_icon(&icons_texture, play_pause_src, (Vec2f){35, 5}, 1.0f, UI_NIL_FLAG);
			ui_icon_end();
			
			ui_button_end();

			ui_row_set_item_margin(50);

			if(ui_push_button("forwards", (Vec2f){5,0}, (Vec2f){64,64}, UI_COLOR_PANEL, UI_BORDER_COLOR_PANEL, UI_NIL_FLAG, 1.8))
			{
				current_value++;
				printf("Current value: %d\n", current_value);
			}
			
				//TODO:: icon setup in here
				ui_push_icon(&icons_texture, UI_ICON_FORWARD_RECT, (Vec2f){0,0}, 1.0f, UI_NIL_FLAG, UI_COLOR_BLACK);
				ui_icon_end();

				
			

			ui_button_end();



	
			/*ui_row_set_item_margin(65);
			ui_push_text("Speed", (Vec2f){5,0}, st  * 1.8f, UI_COLOR_DARK_BLUE, UI_NIL_FLAG);
			ui_text_end();*/


		ui_row_end();


		
			
	ui_panel_end();

	float places_panel_w = ((time_line_panel_w * 0.5f) - 2.0f);
	float places_panel_h = time_line_panel_h;
	float places_panel_x = ((time_line_panel_w + time_line_panel_x) * ui_manager.panel_count) + 7.0f;
	float places_panel_y = time_line_panel_y;


	ui_init_panel("Places panel", (Vec2f){places_panel_x, places_panel_y}, (Vec2f){places_panel_w, places_panel_h}, border_thickness, UI_COLOR_PANEL, 
			   UI_PANEL_STATIC_FLAG | UI_PANEL_SET_BORDER_FLAG, UI_BORDER_COLOR_PANEL);
		//TODO: Debug why the rows position isnt set properly
		ui_row_set(UI_ALIGNMENT_LEFT, (Vec2f){5,10}, 64, 0.5f);


			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_PLACES_PANEL).string_data, (Vec2f){5,0}, st * 2.0f, UI_COLOR_MAIN_TEXT);
			ui_text_end();

		
		ui_row_end();



		ui_container_init("Leftview", {15, 75}, (Vec2f){places_panel_w - 48,0.25f * places_panel_h}, UI_COLOR_PANEL, UI_BORDER_COLOR_PANEL, 2.0f, UI_NIL_FLAG);
			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_LEFT_VIEW_CONTAINER).string_data, (Vec2f){10,0}, st * 1.5f, UI_COLOR_SUB_TEXT);
			ui_text_end();
			ui_push_icon(&icons_texture, UI_ICON_DOT_RECT, (Vec2f){0, 37}, 0.5, UI_NIL_FLAG, UI_COLOR_PLAY_BUTTON);
			ui_icon_end();

			ui_push_text("The Battery", (Vec2f){27,33}, st * 3.0f, UI_COLOR_MAIN_TEXT);
			ui_text_end();

	//FIX: button code, so that if you use a lable flag it will auto adjust the size of the button to the size of the text
			ui_push_button("Changebtn1", (Vec2f){places_panel_w - 175.0f, 35}, (Vec2f){86, 32}, UI_COLOR_CHANGE_BUTTON, UI_COLOR_CHANGE_BUTTON, UI_NIL_FLAG);
				ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_CHANGE).string_data, (Vec2f){15,5}, st * 1.8f, UI_COLOR_RIVER_TEAL);
				ui_text_end();
			ui_button_end();

		ui_container_end();

		ui_container_init("Rightview", {15, 225}, (Vec2f){places_panel_w - 48,0.25f * places_panel_h}, UI_COLOR_PANEL, UI_BORDER_COLOR_PANEL, 2.0f, UI_NIL_FLAG);
			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_RIGHT_VIEW_CONTAINER).string_data, (Vec2f){10,0}, st * 1.5f, UI_COLOR_SUB_TEXT);
			ui_text_end();
			ui_push_icon(&icons_texture, UI_ICON_DOT_RECT, (Vec2f){0,37}, 0.5, UI_NIL_FLAG, UI_COLOR_DIFFERENT_DAY_BUTTON);
			ui_icon_end();


	//TODO: Set data that is going to determine the string data to show for the left view and right view for both containers
			ui_push_text("Turkey point", (Vec2f){27,33}, st * 3.0f, UI_COLOR_MAIN_TEXT);
			ui_text_end();
			
			ui_push_button("Changebtn2", (Vec2f){places_panel_w - 175.0f, 35}, (Vec2f){86, 32}, UI_COLOR_CHANGE_BUTTON, UI_COLOR_CHANGE_BUTTON, UI_NIL_FLAG);
				ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_CHANGE).string_data, (Vec2f){15,5}, st * 1.8f, UI_COLOR_RIVER_TEAL);
				ui_text_end();
			ui_button_end();





		ui_container_end();
		
		




	ui_panel_end();

	float stats_panel_w = places_panel_w;
	float stats_panel_h = places_panel_h;
	float stats_panel_x = (places_panel_x + stats_panel_w) + 5.0f; //+ time_line_panel_w;
	float stats_panel_y = places_panel_y;

	ui_init_panel("Dates/Stats panel", (Vec2f){stats_panel_x, stats_panel_y}, (Vec2f){stats_panel_w, stats_panel_h}, border_thickness, UI_COLOR_PANEL, 
			   UI_PANEL_STATIC_FLAG | UI_PANEL_SET_BORDER_FLAG, UI_BORDER_COLOR_PANEL);

		ui_row_set(UI_ALIGNMENT_LEFT, (Vec2f){5, 10}, 64, 0.5f);
			//TODO: Change to a thicker version of the font
			//Needs to be semi bold
			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_TIDAL_DATA_PANEL).string_data, (Vec2f){0,0}, st * 2.0f, UI_COLOR_MAIN_TEXT);
			ui_text_end();


			ui_row_set_item_margin(st * 1437.0f);

		ui_row_end();


		ui_container_init("Low stats", (Vec2f){15, 75}, (Vec2f){stats_panel_w * 0.45f, stats_panel_h * 0.45f}, UI_COLOR_HIGHEST_TIDE, UI_COLOR_PANEL, 0.0f, UI_NIL_FLAG);

		ui_container_end();

		ui_container_init("High stats", (Vec2f){(stats_panel_w * 0.45f) + 25.0f, 75}, (Vec2f){stats_panel_w * 0.45f, stats_panel_h * 0.45f}, UI_COLOR_LOWEST_TIDE, UI_COLOR_PANEL, 0.0f, UI_NIL_FLAG);

		ui_container_end();


		ui_push_button("Select day", (Vec2f){(stats_panel_w * 0.5f) - 118.0f, (stats_panel_h * 0.45f) + 100.0f}, (Vec2f){stats_panel_w * 0.5f, stats_panel_h * 0.25f}, UI_COLOR_DIFFERENT_DAY_BUTTON, 
				 UI_COLOR_DIFFERENT_DAY_BUTTON_SHADOW, UI_BUTTON_BORDER_SHADOWED_FLAG, 10.0f
				 );

			ui_push_icon(&icons_texture, UI_ICON_CALENDAR_RECT, (Vec2f){10,30}, 0.8, UI_NIL_FLAG);
			ui_icon_end();

		ui_button_end();




	ui_panel_end();

//	float status_panel_y = (current_window_height * 0.5f) + 232.0f;


	float status_text_scalar_x = status_panel_w;
	float status_text_scalar_y = status_panel_h;

	float status_text_scale = status_text_scalar_x < status_text_scalar_y ? status_text_scalar_x : status_text_scalar_y;

	ui_init_panel("Status panel", (Vec2f){status_panel_x, status_panel_y}, (Vec2f){status_panel_w, status_panel_h}, border_thickness, UI_COLOR_PANEL, 
			   UI_PANEL_STATIC_FLAG | UI_PANEL_SET_BORDER_FLAG, UI_BORDER_COLOR_PANEL);

/*	String16 status_txt = string16_lit_fmt(&app->global_app_arena, "%s", text_manager_get_text(&text_manager, TEXT_CATEGORY_SELECTED_LANGUAGE_LEFT).string_data);
	ui_push_text((const char*)status_txt.string_data, (Vec2f){status_text_scalar_x + 5.0f,0}, 3.0f * status_text_scale, UI_COLOR_MAIN_TEXT);
	ui_text_end();

	status_txt = string16_lit_fmt(&app->global_app_arena, "%s", text_manager_get_text(&text_manager, TEXT_CATEGORY_SELECTED_LANGUAGE_RIGHT).string_data);
	ui_push_text((const char*)status_txt.string_data, (Vec2f){status_text_scalar_x + 62.5f ,0}, 3.0 * status_text_scale, UI_COLOR_MAIN_TEXT);
	ui_text_end();*/

		
	String16 labels[2] = {[0] = STR16_LIT("English"), [1] = STR16_LIT("Español")};
	Color text_colors[2] = {[0] = UI_COLOR_WHITE, [1] = UI_COLOR_MAIN_TEXT};
	ui_push_toggle("Language", (Vec2f){10,10}, (Vec2f){128, 32}, UI_COLOR_PLAY_BUTTON, UI_COLOR_HIGHEST_TIDE, &toggle_state, UI_TOGGLE_LABLED_FLAG, 0.0f,labels, text_colors);
	ui_toggle_end();
	ui_push_text((const char*)platform_get_time(&app->global_app_arena).string_data, (Vec2f){status_text_scalar_x - 275.0f, 10 }, 1.0, UI_COLOR_MAIN_TEXT, UI_NIL_FLAG);
	ui_text_end();



	ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_VERSION_NOTE).string_data, (Vec2f){status_text_scalar_x - 200.0f, 15}, 0.7, UI_COLOR_MAIN_TEXT, UI_NIL_FLAG);
	ui_text_end();




	

	ui_panel_end();




	

	
	ui_render();
	//	graphics_update(&graphics);
//	graphics_render(&graphics);
	screen_manager_update(&screen_manager, value,app->get_platform()->platform_handle.platform_window.delta_time);
    screen_manager_render(&screen_manager, &graphics, current_window_width, current_window_height);

	ui_flush();

/*	platform_start_window(app->get_platform());
	glClearColor(0.0, 0.0,0,1.0);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);*/

	platform_end_window(app->get_platform());

	printf("DELTA TIME: %f\n", app->get_platform()->platform_handle.platform_window.delta_time);
//	arena_reset(&app->global_app_arena);
		
	
}

entry_point
{
	app = new App(application_loop);
	text_manager_initialize(&text_manager);	
	






	

	/*if(!platform_win32_have_received_connection(&app->get_platform()->platform_handle))
	{

		fprintf(stderr, "Connection has failed\n");
		exit(EXIT_FAILURE); 
		//TODO: for now we just exit, but later
		// we should plan on doing a loop that checks for an available connection every couple seconds 
		
	}*/
	//graphics = new Graphics(app->get_platform()->platform_handle.platform_window.width, app->get_platform()->platform_handle.platform_window.height);
	graphics_init(&graphics, app->get_platform()->platform_handle.platform_window.width, app->get_platform()->platform_handle.platform_window.height);
	current_window_width = app->get_platform()->platform_handle.platform_window.client_width;
    current_window_height = app->get_platform()->platform_handle.platform_window.client_height;
	//graphics_setup(&graphics);
	/*Station test = noaa::get_water_levels();
	printf("Size of levels: %zu\n", test.levels.size());

	for(u64 idx = 0; idx < test.levels.size(); ++idx)
	{
		printf("Timestamps: %s\n", test.levels[idx].time.c_str());
	}
	printf("Test: %f", test.latitude);*/
	ui_manager_init(&app->get_platform()->platform_handle.platform_window.client_width, &app->get_platform()->platform_handle.platform_window.client_height, &app->get_platform()->platform_handle.platform_window.delta_time);
	screen_manager_init(&app->global_app_arena, &screen_manager,app->get_platform()->platform_handle.platform_window.client_width, app->get_platform()->platform_handle.platform_window.client_height, true);
	

	icons_texture = texture_init("assets/icons.png", TEXTURE_2D);
	app->run();
	delete app;
	app = nullptr;

	return 0;
}



