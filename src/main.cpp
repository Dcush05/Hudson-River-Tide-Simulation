#include "app.h"
#include "glm/ext/matrix_clip_space.hpp"
#include "graphics/Camera.hpp"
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
#include "api/tidal_predictions.hpp"
#include <sys/stat.h>
#define	SLIDER_SUB_TEXT_COUNT 4 
App* app = nullptr;

Screen_Manager screen_manager{};
Graphics graphics;
Language_Text_Manager text_manager;
uint32_t current_window_width = 0;

s64 value = 0;
s64 current_value = 0;
s32 left_change_container_val = -1;
s32 right_change_container_val = -1;
s32 last_left_change_container_val = -1;
s32 last_right_change_container_val = -1;
uint32_t current_window_height = 0;

bool left_popup = false;
bool right_popup = false;

bool toggle_state = true;
bool speed_toggle = true;
bool auto_play = false;

Texture icons_texture;
Application_Loop_Callback_Func_Handle application_loop()
{
	
	float current_rotation_x = 0.0f;
	float current_rotation_z =  0.0f;
	float test_z = 0.0f;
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

		const float yaw_speed   = 0.03f;
		const float pitch_speed = 0.03f;
		const float zoom_speed  = 0.35f;

		float delta_yaw   = 0.0f;
		float delta_pitch = 0.0f;
		float zoom_delta  = 0.0f;

	// A / D: orbit left / right (yaw)
	if (platform_event_key_handle(app->get_platform(), KEY_A, KEY_PRESSED))
	{
		delta_yaw -= yaw_speed;
	}
	if (platform_event_key_handle(app->get_platform(), KEY_D, KEY_PRESSED))
	{
		delta_yaw += yaw_speed;
	}

	// Q / E: pitch up / down
	if (platform_event_key_handle(app->get_platform(), KEY_Q, KEY_PRESSED))
	{
		delta_pitch += pitch_speed;
	}
	if (platform_event_key_handle(app->get_platform(), KEY_E, KEY_PRESSED))
	{
		delta_pitch -= pitch_speed;
	}

	// W / S: zoom in / out toward/away from target
	if (platform_event_key_handle(app->get_platform(), KEY_W, KEY_PRESSED))
	{
		zoom_delta -= zoom_speed;
	}
	if (platform_event_key_handle(app->get_platform(), KEY_S, KEY_PRESSED))
	{
		zoom_delta += zoom_speed;
	}
	if(platform_event_key_handle(app->get_platform(), KEY_F, KEY_PRESSED))
	{
		Screen* left_scr = &screen_manager.left_screens[screen_manager.left_idx];
		left_scr->is_3d = !left_scr->is_3d;

	}
	if(platform_event_key_handle(app->get_platform(), KEY_G, KEY_PRESSED))
	{
		Screen* right_scr = &screen_manager.right_screens[screen_manager.right_idx];
		right_scr->is_3d = !right_scr->is_3d;

	}
	
	
	
	

	if (delta_yaw != 0.0f || delta_pitch != 0.0f || zoom_delta != 0.0f)
	{
		//const int station_indices[] = { STATION_THE_BATTERY, STATION_TURKEY_POINT_NEERS_HR, STATIO };
	
		Screen* left_scr = &screen_manager.left_screens[screen_manager.left_idx];

		Screen* right_scr = &screen_manager.right_screens[screen_manager.right_idx];
		if(left_scr->is_3d)
		{
			vec3 left_target(left_scr->model_object.middle_point.x,
					left_scr->model_object.middle_point.y,
					left_scr->model_object.middle_point.z);
			camera_orbit_delta(&left_scr->camera, left_target, delta_yaw, delta_pitch, zoom_delta);
		
		}
		if(right_scr->is_3d)
		{
			vec3 right_target(right_scr->model_object.middle_point.x,
					right_scr->model_object.middle_point.y,
					right_scr->model_object.middle_point.z);
			camera_orbit_delta(&right_scr->camera, right_target, delta_yaw, delta_pitch, zoom_delta);
		

		}

		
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
	ui_manager.graphics.projection2d = glm::ortho(0.0f, (float)current_window_width, (float)current_window_height, 0.0f, -1.0f, 1.0f);
	ui_manager.text_renderer.projection = ui_manager.graphics.projection2d;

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

	Color text_colors[2] = {[0] = UI_COLOR_WHITE, [1] = UI_COLOR_MAIN_TEXT};
	ui_init_panel("Control panel", (Vec2f){
	time_line_panel_x, time_line_panel_y }, (Vec2f){(float)time_line_panel_w, time_line_panel_h}, border_thickness, UI_COLOR_PANEL, UI_PANEL_SET_BORDER_FLAG | UI_PANEL_STATIC_FLAG, UI_BORDER_COLOR_PANEL);


	
		ui_row_set(UI_ALIGNMENT_LEFT, (Vec2f){5, 10}, 64, 0.5f);
			String16 row1txt = string16_lit_fmt(&app->global_app_arena, "%s: %s", text_manager_get_text(&text_manager, TEXT_CATEGORY_TIMESTAMP_SLIDER).string_data,
										  screen_manager.left_screens[screen_manager.left_idx].station.water_levels.levels[last_value].time.string_data);

			//TODO: Change to a thicker version of the font
			//Needs to be semi bold
			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_TIME_TRAVEL_PANEL).string_data, (Vec2f){0,0}, st * 2.0f, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG);
			ui_text_end();

			ui_row_set_item_margin(st * 1600.0f);

			ui_push_text((const char*)text_format_timestamp(&text_manager, &app->global_app_arena,(const char*)screen_manager.left_screens[screen_manager.left_idx].station.water_levels.levels[last_value].time.string_data).string_data, (Vec2f){0,10}, st * 1.8f, UI_COLOR_TEXT_HIGHLIGHT_TIMESTAMP, UI_TEXT_INCLUDE_RECT_FLAG | UI_TEXT_RENDER_BOLD_FLAG,0, 32,(Vec2f){10.0f, 0.75}, UI_COLOR_RECT_HIGHLIGHT_TIMESTAMP);
			ui_text_end();
		
		ui_row_end();
	
		ui_row_set(UI_ALIGNMENT_LEFT, (Vec2f){5, 0}, 64, 0.5f);
			//TODO: Instead of returning the value, just have it has a paramter that requires a pointer 
			s32 slider_max_bound = min((int)screen_manager.left_screens[screen_manager.left_idx].station.water_levels.count - 1,(int)screen_manager.right_screens[screen_manager.right_idx].station.water_levels.count - 1);
			value = ui_push_slider("slider1", (Vec2f){5,0}, (Vec2f){(float)time_line_panel_w - 20, 25},(Color){UI_COLOR_LIGHT_BLUE}, (Vec2i){0, slider_max_bound}, auto_play, &current_value,UI_SLIDER_AT_START_FLAG | UI_SLIDER_BOTTOM_SUBTEXT_FLAG, !speed_toggle ? 0.0003 : 0.00006);
			if(!is_popup_active())
			{
				u64 available_time_stamps = min(screen_manager.left_screens[screen_manager.left_idx].timestamp_manager.count,screen_manager.right_screens[screen_manager.right_idx].timestamp_manager.count);
				for(u64 idx = 0; idx < available_time_stamps; ++idx)
				{
					
					ui_push_text((const char*)screen_manager.left_screens[screen_manager.left_idx].timestamp_manager.timestamp_str[idx].string_data, (Vec2f){0, 0}, st * 2.0f, UI_COLOR_MAIN_TEXT, UI_NIL_FLAG, 256.0f);
					ui_text_end();

				}
			}

		
			
		ui_slider_end();
		
			
		ui_row_end();

		ui_row_set(UI_ALIGNMENT_LEFT, (Vec2f){5, 0}, 64, 0.5f);

			if(ui_push_button("backwards", (Vec2f){5,0}, (Vec2f){64,64}, UI_COLOR_PANEL, UI_BORDER_COLOR_PANEL, UI_NIL_FLAG, 1.8))
			{
				current_value--;
				right_popup = false;
				left_popup = false;
				printf("Current value: %lld\n", current_value);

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
			if(play_is_pressed)
			{

				right_popup = false;
				left_popup = false;
			}
				
			if(!is_popup_active())
			{
				if(play_is_pressed && !play_was_down)
				{
					auto_play = !auto_play;
				}
				play_was_down = play_is_pressed;

			}
						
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
				right_popup = false;
				left_popup = false;
				printf("Current value: %lld\n", current_value);
			}
			
				//TODO:: icon setup in here
				ui_push_icon(&icons_texture, UI_ICON_FORWARD_RECT, (Vec2f){0,0}, 1.0f, UI_NIL_FLAG, UI_COLOR_BLACK);
				ui_icon_end();

			ui_button_end();

			ui_row_set_item_margin(135);
			
			String16 speed_labels[2];
			speed_labels[0] = text_manager_get_text(&text_manager, TEXT_CATEGORY_SLOW);
			speed_labels[1] = text_manager_get_text(&text_manager, TEXT_CATEGORY_FAST);

			ui_push_toggle("speedtoggle", (Vec2f){0, 5}, (Vec2f){128, 32}, UI_COLOR_PLAY_BUTTON, UI_COLOR_HIGHEST_TIDE, &speed_toggle, UI_TOGGLE_LABLED_FLAG, 0.0f, speed_labels, text_colors);
			ui_toggle_end();

			ui_row_set_item_margin(178.5f);
			if(!is_popup_active())
			{	

				ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_SPEED).string_data, (Vec2f){0,0.65}, st * 2.1, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG);
				ui_text_end();


			}
		
			ui_row_end();
			

			ui_row_set(UI_ALIGNMENT_LEFT, (Vec2f){5.0,215}, st * 1.8, 0.0);

			if(!is_popup_active())
			{

				ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_CONTROL).string_data, (Vec2f){0,0}, st * 2.1, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG);

				ui_text_end();
			}


			ui_row_end();

			ui_row_set(UI_ALIGNMENT_LEFT, (Vec2f){5.0,230}, st * 1.8, 0.0);

			if(!is_popup_active())
			{
				ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_W_S).string_data , (Vec2f){0,0}, st * 1.8, UI_COLOR_MAIN_TEXT);
				ui_text_end();
			}

			ui_row_end();
			ui_row_set(UI_ALIGNMENT_LEFT, (Vec2f){5.0,245}, st * 1.8, 0.0);

			if(!is_popup_active())
			{

				ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_A_D).string_data, (Vec2f){0,0}, st * 1.8, UI_COLOR_MAIN_TEXT);
				ui_text_end();
			}

			ui_row_end();
			ui_row_set(UI_ALIGNMENT_LEFT, (Vec2f){5.0,260}, st * 1.8, 0.0);

			if(!is_popup_active())
			{

				ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_Q_E).string_data, (Vec2f){0,0}, st * 1.8, UI_COLOR_MAIN_TEXT);
				ui_text_end();
			}

			ui_row_end();
			ui_row_set(UI_ALIGNMENT_LEFT, (Vec2f){5.0,275}, st * 1.8, 0.0);

			if(!is_popup_active())
			{

				ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_F_G).string_data, (Vec2f){0,0}, st * 1.8, UI_COLOR_MAIN_TEXT);
				ui_text_end();
			}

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


			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_PLACES_PANEL).string_data, (Vec2f){5,0}, st * 2.0f, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG);
			ui_text_end();

		
		ui_row_end();



		ui_container_init("Leftview", {15, 75}, (Vec2f){places_panel_w - 48,0.25f * places_panel_h}, UI_COLOR_PANEL, UI_BORDER_COLOR_PANEL, 2.0f, UI_NIL_FLAG);
			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_LEFT_VIEW_CONTAINER).string_data, (Vec2f){10,0}, st * 1.8f, UI_COLOR_SUB_TEXT);
			ui_text_end();
			ui_push_icon(&icons_texture, UI_ICON_DOT_RECT, (Vec2f){0, 37}, 0.5, UI_NIL_FLAG, UI_COLOR_PLAY_BUTTON);
			ui_icon_end();

			ui_push_text((char*)screen_manager.left_screens[screen_manager.left_idx].tag.name.string_data, (Vec2f){27,33}, st * 2.7, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG);
			ui_text_end();

	//FIX: button code, so that if you use a lable flag it will auto adjust the size of the button to the size of the text
	
			static bool change_was_down = false;			
			bool change_is_pressed = ui_push_button("Changebtn1", (Vec2f){places_panel_w - 175.0f, 35}, (Vec2f){86, 32}, UI_COLOR_CHANGE_BUTTON, UI_COLOR_CHANGE_BUTTON, UI_NIL_FLAG);
				ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_CHANGE).string_data, (Vec2f){15,5}, st * 1.8f, UI_COLOR_RIVER_TEAL, UI_TEXT_RENDER_BOLD_FLAG);
				ui_text_end();

			if(change_is_pressed &&  !change_was_down)
			{
				left_popup = !left_popup;
				right_popup = false;
			}
			change_was_down = change_is_pressed;
		//	String16 popup_text[2] = {STR16_LIT("The Battery"), STR16_LIT("Turkey_Point")};
			Ui_List list = create_list();
			last_left_change_container_val = left_change_container_val;
			ui_push_popup_container("popup1", list, (Vec2f){310,time_line_panel_y + 50},(Vec2f){places_panel_w - 40,places_panel_h - 55}, 10, st * 1.8f, 7, &left_popup, &left_change_container_val, UI_COLOR_CHANGE_BUTTON);
			printf("Item that got selected for the left view: %d\n", left_change_container_val);
			screen_change_left_selected(&screen_manager, left_change_container_val);
			if(last_left_change_container_val != left_change_container_val)
			{
				screen_manager.right_screens[screen_manager.right_idx].camera = camera_initialize(&graphics.projection3d,  vec3(-8.5f, 6.4f, 12.0f));
				screen_manager.left_screens[screen_manager.left_idx].camera = camera_initialize(&graphics.projection3d,  vec3(-8.5f, 6.4f, 12.0f));
				screen_manager.left_screens[screen_manager.left_idx].camera = camera_initialize(&graphics.projection3d,  vec3(-8.5f, 6.4f, 12.0f));
				screen_manager.right_screens[screen_manager.right_idx].camera = camera_initialize(&graphics.projection3d,  vec3(-8.5f, 6.4f, 12.0f));
				camera_look_at(&screen_manager.left_screens[screen_manager.left_idx].camera, vec3(screen_manager.left_screens[screen_manager.left_idx].model_center.x,screen_manager.left_screens[screen_manager.left_idx].model_center.z,screen_manager.left_screens[screen_manager.left_idx].model_center.y ));
				camera_look_at(&screen_manager.right_screens[screen_manager.right_idx].camera, vec3(screen_manager.left_screens[screen_manager.left_idx].model_center.x,screen_manager.left_screens[screen_manager.left_idx].model_center.z,screen_manager.left_screens[screen_manager.left_idx].model_center.y ));



			}


				
			ui_button_end();

		ui_container_end();

		ui_container_init("Rightview", {15, 225}, (Vec2f){places_panel_w - 48,0.25f * places_panel_h}, UI_COLOR_PANEL, UI_BORDER_COLOR_PANEL, 2.0f, UI_NIL_FLAG);
			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_RIGHT_VIEW_CONTAINER).string_data, (Vec2f){10,0}, st * 1.8f, UI_COLOR_SUB_TEXT);
			ui_text_end();
			ui_push_icon(&icons_texture, UI_ICON_DOT_RECT, (Vec2f){0,37}, 0.5, UI_NIL_FLAG, UI_COLOR_DIFFERENT_DAY_BUTTON);
			ui_icon_end();


			ui_push_text((char*)screen_manager.right_screens[screen_manager.right_idx].tag.name.string_data, (Vec2f){27,33}, st * 2.7f, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG);
			ui_text_end();
			
			static bool change_was_down2 = false;			
			bool change_is_pressed2 = ui_push_button("Changebtn2", (Vec2f){places_panel_w - 175.0f, 35}, (Vec2f){86, 32}, UI_COLOR_CHANGE_BUTTON, UI_COLOR_CHANGE_BUTTON, UI_NIL_FLAG);
				ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_CHANGE).string_data, (Vec2f){15,5}, st * 1.8f, UI_COLOR_RIVER_TEAL, UI_TEXT_RENDER_BOLD_FLAG);
				ui_text_end();
				if(change_is_pressed2 &&  !change_was_down2)
				{
				//	ui_manager.active_popup = !ui_manager.active_popup;
		//	
					right_popup = !right_popup;
					left_popup = false;
				}
				change_was_down2 = change_is_pressed2;
				last_right_change_container_val = right_change_container_val;
				ui_push_popup_container("popup2", list, (Vec2f){310,time_line_panel_y + 50},(Vec2f){places_panel_w - 40,places_panel_h - 55}, 10, st * 1.8f, 7, &right_popup, &right_change_container_val, UI_COLOR_CHANGE_BUTTON);
				printf("Item that got selected for the right view: %d\n", right_change_container_val);
				screen_change_right_selected(&screen_manager, right_change_container_val);
				if(last_right_change_container_val != right_change_container_val)
				{
					screen_manager.left_screens[screen_manager.left_idx].camera = camera_initialize(&graphics.projection3d,  vec3(-8.5f, 6.4f, 12.0f));
					screen_manager.right_screens[screen_manager.right_idx].camera = camera_initialize(&graphics.projection3d,  vec3(-8.5f, 6.4f, 12.0f));
					camera_look_at(&screen_manager.left_screens[screen_manager.left_idx].camera, vec3(screen_manager.left_screens[screen_manager.left_idx].model_center.x,screen_manager.left_screens[screen_manager.left_idx].model_center.z,screen_manager.left_screens[screen_manager.left_idx].model_center.y ));
					camera_look_at(&screen_manager.right_screens[screen_manager.right_idx].camera, vec3(screen_manager.left_screens[screen_manager.left_idx].model_center.x,screen_manager.left_screens[screen_manager.left_idx].model_center.z,screen_manager.left_screens[screen_manager.left_idx].model_center.y ));


				}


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
			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_TIDAL_DATA_PANEL).string_data, (Vec2f){0,0}, st * 2.0f, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG);
			ui_text_end();
			ui_row_set_item_margin(st * 1437.0f);

		ui_row_end();


		ui_container_init("Lv stats", (Vec2f){15, 75}, (Vec2f){stats_panel_w * 0.45f, stats_panel_h * 0.50f}, UI_COLOR_HIGHEST_TIDE, UI_COLOR_PANEL, 0.0f, UI_NIL_FLAG);
			ui_push_icon(&icons_texture, UI_ICON_DOT_RECT, (Vec2f){0,0}, 0.5, UI_NIL_FLAG, UI_COLOR_PLAY_BUTTON);
			ui_icon_end();
			ui_push_text((char*)screen_manager.left_screens[screen_manager.left_idx].tag.name.string_data, (Vec2f){30,2.5}, st * 2.0f, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG);

			ui_text_end();
			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_HIGH_TIDE).string_data, (Vec2f){10,35}, st * 2.0f, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG);
			ui_text_end();
			

			String16 tide_with_time = string16_lit_fmt(&app->global_app_arena, "%.2f ft (%s)",screen_manager.left_screens[screen_manager.left_idx].station.stats.current_high_tide, (char*)text_format_clock(&text_manager, &app->global_app_arena, (char*)screen_manager.left_screens[screen_manager.left_idx].station.stats.high_tide_time.string_data).string_data);
			ui_push_text((char*)tide_with_time.string_data, (Vec2f){100,37}, st * 1.75f, UI_COLOR_MAIN_TEXT, UI_NIL_FLAG);
			ui_text_end();


		
			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_LOW_TIDE).string_data, (Vec2f){10,60}, st * 2.0f, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG);
			ui_text_end();
			

			tide_with_time = string16_lit_fmt(&app->global_app_arena, "%.2f ft (%s)",screen_manager.left_screens[screen_manager.left_idx].station.stats.current_low_tide, (char*)text_format_clock(&text_manager, &app->global_app_arena, (char*)screen_manager.left_screens[screen_manager.left_idx].station.stats.low_tide_time.string_data).string_data);
			ui_push_text((char*)tide_with_time.string_data, (Vec2f){100,62}, st * 1.75f, UI_COLOR_MAIN_TEXT, UI_NIL_FLAG);
			ui_text_end();

			
		ui_container_end();

		ui_container_init("Rv stats", (Vec2f){(stats_panel_w * 0.45f) + 25.0f, 75}, (Vec2f){stats_panel_w * 0.45f, stats_panel_h * 0.50f}, UI_COLOR_LOWEST_TIDE, UI_COLOR_PANEL, 0.0f, UI_NIL_FLAG);

			ui_push_icon(&icons_texture, UI_ICON_DOT_RECT, (Vec2f){0,0}, 0.5, UI_NIL_FLAG, UI_COLOR_DIFFERENT_DAY_BUTTON);
			ui_icon_end();
			ui_push_text((char*)screen_manager.right_screens[screen_manager.right_idx].tag.name.string_data, (Vec2f){30,2.5}, st * 2.0f, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG);
			ui_text_end();


			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_HIGH_TIDE).string_data, (Vec2f){10,35}, st * 2.0f, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG);
			ui_text_end();
			

			tide_with_time = string16_lit_fmt(&app->global_app_arena, "%.2f ft (%s)",screen_manager.right_screens[screen_manager.right_idx].station.stats.current_high_tide, (char*)text_format_clock(&text_manager, &app->global_app_arena, (char*)screen_manager.right_screens[screen_manager.right_idx].station.stats.high_tide_time.string_data).string_data);
			ui_push_text((char*)tide_with_time.string_data, (Vec2f){100,37}, st * 1.75f, UI_COLOR_MAIN_TEXT, UI_NIL_FLAG);
			ui_text_end();


		
			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_LOW_TIDE).string_data, (Vec2f){10,60}, st * 2.0f, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG);
			ui_text_end();
			

			tide_with_time = string16_lit_fmt(&app->global_app_arena, "%.2f ft (%s)",screen_manager.right_screens[screen_manager.right_idx].station.stats.current_low_tide, (char*)text_format_clock(&text_manager, &app->global_app_arena, (char*)screen_manager.right_screens[screen_manager.right_idx].station.stats.low_tide_time.string_data).string_data);
			ui_push_text((char*)tide_with_time.string_data, (Vec2f){100,62}, st * 1.75f, UI_COLOR_MAIN_TEXT, UI_NIL_FLAG);
			ui_text_end();


		ui_container_end();


		/*ui_push_button("Select day", (Vec2f){(stats_panel_w * 0.5f) - 118.0f, (stats_panel_h * 0.45f) + 100.0f}, (Vec2f){stats_panel_w * 0.5f, stats_panel_h * 0.25f}, UI_COLOR_DIFFERENT_DAY_BUTTON, 
				 UI_COLOR_DIFFERENT_DAY_BUTTON_SHADOW, UI_BUTTON_BORDER_SHADOWED_FLAG, 10.0f
				 );

			ui_push_icon(&icons_texture, UI_ICON_CALENDAR_RECT, (Vec2f){10,30}, 0.8, UI_NIL_FLAG);
			ui_icon_end();

		ui_button_end();*/

	ui_panel_end();



	float status_text_scalar_x = status_panel_w;
	float status_text_scalar_y = status_panel_h;

	float status_text_scale = status_text_scalar_x < status_text_scalar_y ? status_text_scalar_x : status_text_scalar_y;

	ui_init_panel("Status panel", (Vec2f){status_panel_x, status_panel_y}, (Vec2f){status_panel_w, status_panel_h}, border_thickness, UI_COLOR_PANEL, 
			   UI_PANEL_STATIC_FLAG | UI_PANEL_SET_BORDER_FLAG, UI_BORDER_COLOR_PANEL);

		String16 labels[2] = {[0] = STR16_LIT("English"), [1] = STR16_LIT("Español")};
		ui_push_toggle("Language", (Vec2f){10,10}, (Vec2f){128, 32}, UI_COLOR_PLAY_BUTTON, UI_COLOR_HIGHEST_TIDE, &toggle_state, UI_TOGGLE_LABLED_FLAG, 0.0f,labels, text_colors);
		ui_toggle_end();
		#ifdef DEBUG
		ui_push_text((const char*)text_format_clock(&text_manager,&app->global_app_arena, (const char*)platform_get_time(&app->global_app_arena).string_data).string_data, (Vec2f){status_text_scalar_x - 275.0f, 10 }, 1.0, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG);
		#else

		ui_push_text((const char*)text_format_clock(&text_manager,&app->global_app_arena, (const char*)platform_get_time(&app->global_app_arena).string_data).string_data, (Vec2f){status_text_scalar_x - 225.0f, 10 }, 1.0, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG);
		#endif

		ui_text_end();



		#ifdef DEBUG
			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_VERSION_NOTE).string_data, (Vec2f){status_text_scalar_x - 200.0f, 15}, 0.7, UI_COLOR_MAIN_TEXT, UI_NIL_FLAG);
		#else

			ui_push_text((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_VERSION_NOTE).string_data, (Vec2f){status_text_scalar_x - 125.0f, 15}, 0.7, UI_COLOR_MAIN_TEXT, UI_NIL_FLAG);
		#endif

		ui_text_end();


	

	

	ui_panel_end();

	
	ui_render();

	screen_manager_update(&screen_manager, value,app->get_platform()->platform_handle.platform_window.delta_time);
    screen_manager_render(&screen_manager, &graphics, current_window_width, current_window_height);
	ui_flush();
	platform_end_window(app->get_platform());
//	printf("DELTA TIME: %f\n", app->get_platform()->platform_handle.platform_window.delta_time);
		
	
}

entry_point
{
	app = new App(application_loop);
	text_manager_initialize(&text_manager);	
	

	#ifdef WIN32_PLATFORM_ENABLED
	bool is_connected = platform_win32_have_received_connection(&app->get_platform()->platform_handle);
	if(!is_connected){ fprintf(stderr, "Connection has failed\n"); }
	#else
	bool is_connected = true;
	#endif
	graphics_init(&graphics, app->get_platform()->platform_handle.platform_window.width, app->get_platform()->platform_handle.platform_window.height);
	current_window_width = app->get_platform()->platform_handle.platform_window.client_width;
    current_window_height = app->get_platform()->platform_handle.platform_window.client_height;
	ui_manager_init(&app->get_platform()->platform_handle.platform_window.client_width, &app->get_platform()->platform_handle.platform_window.client_height, &app->get_platform()->platform_handle.platform_window.delta_time);
	screen_manager_init(&screen_manager,&text_manager,app->get_platform()->platform_handle.platform_window.client_width, app->get_platform()->platform_handle.platform_window.client_height, &graphics.projection3d, &graphics.projection2d, is_connected);

	

	icons_texture = texture_init("assets/icons.png", TEXTURE_2D);
	app->run();
	delete app;
	app = nullptr;

	return 0;
}



