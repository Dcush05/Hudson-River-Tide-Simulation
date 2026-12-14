#include "screen.hpp"
#include "Camera.hpp"
#include "Graphics.hpp"
#include "Object.hpp"
#include "Ui.hpp"
#include "glm/ext/vector_float3.hpp"
#include "graphics.hpp"
#include <cfloat>



#define UI_STARTER_WIDTH 100
#define FT_TO_M 0.3048

//TODO: Implement live vs static calculations at some point
String16 test[MAX_TIMESTAMP_STR_COUNT] = {[0] = STR16_LIT("12am"),[1] = STR16_LIT("6am"),[2] = STR16_LIT("12pm"),[3] = STR16_LIT("6pm"), [4] = STR16_LIT("12am") };



Internal void tidal_prediction_init(StationHarmonic* station, TidalConstituent* active, u64 count, double jd_epoch)
{
	AstroAngles ang = compute_astro_angles(jd_epoch);
	build_constituents(station, count, &ang, active);
}

Screen screen_create(Arena* arena, Station_Tag tag, bool is_live, s32 type)
{
	Screen new_screen{};
	
	new_screen.model_object = object_init(OBJECT_TERRAIN_MODEL_3D);
	object_generate_from_file(arena,&new_screen.model_object, (char*)tag.model_path.string_data, (Vec2f){0}, (Vec4f){0}, (Vec2f){0});
	new_screen.text_object = object_init(OBJECT_TERRAIN_MODEL_2D);
	object_generate_from_file(arena,&new_screen.text_object, (char*)tag.text_path.string_data, (Vec2f){-12.5,0}, (Vec4f){0,0,1344,756}, (Vec2f){0.75,0.6560847f});
	

	
	new_screen.tag = tag;

	new_screen.initial_height = 0.25;
	if(is_live)
	{
		if(tag.is_live)
		{
			new_screen.station = noaa::get_water_levels(arena, (char*)tag.id.string_data, "today");
			new_screen.limit_water_levels = new_screen.station.water_levels.count - 1;
			new_screen.current_water_level_idx = new_screen.station.water_levels.count - 1;

			if(!new_screen.station.water_levels.levels[new_screen.station.water_levels.count - 1].value)
			{
				fprintf(stderr, "Failed to retrieve height value data from station...defaulting\n");
			}else {
			//	new_screen.initial_height = new_screen.station.levels[new_screen.current_water_level_idx].value.value();
				//
				new_screen.initial_height = new_screen.station.water_levels.levels[new_screen.current_water_level_idx].value;
			}


		}

	}

	if(!is_live || new_screen.station.type == STATION_NOT_INITIALIZED){
		String16 time = platform_get_time(arena); //	String16 time = string16_lit_fmt(arena, "%d-%d-%d %d:%d", lt.wYear, lt.wMonth,lt.wDay, lt.wHour, lt.wMinute);
		String8 time_str8 = STR8_LIT((const char*)time.string_data);
		//
		
		String8* time_split = string8_split(arena, time_str8.string_data, ' ');
		String8* year_month_day_split = string8_split(arena, time_split[0].string_data, '-');
		String8* clock_split = string8_split(arena, time_split[1].string_data, ':');
		

		s32 year = atoi((const char*)year_month_day_split[0].string_data);
		s32 month = atoi((const char*)year_month_day_split[1].string_data);
		s32 day = atoi((const char*)year_month_day_split[2].string_data);


		s32 hour = atoi((const char*)clock_split[0].string_data);
		s32 minute = atoi((const char*)clock_split[1].string_data);


		f64 time_hours = (f64)hour + ((f64)minute / 60.0);
		double jd_epoch = julian_day_utc(year, month, day, time_hours);


		TidalConstituent active[5];
		tidal_prediction_init((StationHarmonic*)station_harmonics[type], active, CONST_COUNT, jd_epoch);
		
		double h0 = 2.47; 
		s32 total_minutes_in_day = 60 * 24;
		for (int minute = 0; minute <= total_minutes_in_day; minute += 6) 
		{
			s32 hour = minute / 60;
			s32 min_of_hour = minute % 60;
			f64 t = minute / 60.0;
			u64* current_count = &new_screen.station.water_levels.count;
			new_screen.station.water_levels.levels[(*current_count)].value = predict_tide(t, h0, active, CONST_COUNT, 1) * FT_TO_M;
			new_screen.station.water_levels.levels[(*current_count)].time = string8_lit_fmt(arena,(char*) "%d-%d-%d %d:%d", year, month, day, hour, min_of_hour);
			(*current_count)++;
		}
		
		new_screen.station.water_levels.capacity = MAX_WATER_LEVEL_COUNT;
		new_screen.station.water_levels.count = MAX_WATER_LEVEL_COUNT;
		new_screen.limit_water_levels = new_screen.station.water_levels.count - 1;
		new_screen.current_water_level_idx = new_screen.station.water_levels.count - 1;
		new_screen.initial_height = new_screen.station.water_levels.levels[new_screen.current_water_level_idx].value;
		new_screen.station.type = STATION_INITIALIZED_FROM_MANUAL_PREDICTION;



	}
	new_screen.current_height = new_screen.initial_height;



	if(new_screen.station.water_levels.count >= 5)
	{
		for(u64 idx = 0; idx < new_screen.station.water_levels.count; ++idx)
		{
			u32 val = idx;
			if(val % 60 == 0)
			{
				new_screen.timestamp_manager.timestamp_str[new_screen.timestamp_manager.count] = STR16_LIT((char*)test[new_screen.timestamp_manager.count].string_data);
				new_screen.timestamp_manager.count++;
			}else
			{
				if(new_screen.station.water_levels.count < MAX_TIMESTAMP_STR_COUNT)
				{
						new_screen.timestamp_manager.timestamp_str[new_screen.timestamp_manager.count] = STR16_LIT("...");
						new_screen.timestamp_manager.count++;
				}
				
			}
		}
	}	

	//NOTE: (Dylan) getting the current highest tide in the data set and the lowest tide
	
	


	new_screen.station.stats.current_high_tide = -FLT_MAX;
	new_screen.station.stats.current_low_tide = FLT_MAX;
	
	if(new_screen.station.water_levels.count > 0)
	{
		for(u64 idx = 0; idx < new_screen.station.water_levels.count; ++idx)
		{

			f32 water_level_in_ft = new_screen.station.water_levels.levels[idx].value / FT_TO_M;
			if(new_screen.station.stats.current_high_tide < water_level_in_ft)
			{
				new_screen.station.stats.current_high_tide = water_level_in_ft;
				new_screen.station.stats.high_tide_time = STR16_LIT((const char*)new_screen.station.water_levels.levels[idx].time.string_data);
				
			}

			if(new_screen.station.stats.current_low_tide > water_level_in_ft)
			{
				new_screen.station.stats.current_low_tide = water_level_in_ft;
				new_screen.station.stats.low_tide_time = STR16_LIT((const char*)new_screen.station.water_levels.levels[idx].time.string_data);
				
			}
		}
	}



	printf("High tide: %f(%s), Low tide: %f(%s)\n", new_screen.station.stats.current_high_tide, (char*)new_screen.station.stats.high_tide_time.string_data, new_screen.station.stats.current_low_tide, (char*)new_screen.station.stats.low_tide_time.string_data);
	
	//NOTE: Generate limits based on grass
	object_generate_water_limits(&new_screen.model_object);
	object_generate_water_limits(&new_screen.text_object);
	new_screen.water_floor_y         = 450.0f;  // riverbed (quad bottom only)
	new_screen.water_surface_high_y  = 124.0f;  // bank top
	new_screen.water_surface_low_y   = 124.0f + 125.0f;  // ~70px of travel
	new_screen.water_min_tide = 0.0f * FT_TO_M;
	new_screen.water_max_tide = 6.0f * FT_TO_M;
	new_screen.display_tide   = new_screen.current_height;

	quad2d_build_water(arena, &new_screen.water_verts,
					   -12.5f, -12.5f + 1344.0f * 0.75f,
					   new_screen.water_floor_y, new_screen.water_surface_high_y);

	
	new_screen.screen_flag |= SCREEN_ACTIVE;
	new_screen.is_3d = true;
	return new_screen;
}


void screen_obj_init(Screen* screen)
{
	glGenVertexArrays(1, &screen->model_object.mesh.vao);
	glBindVertexArray(screen->model_object.mesh.vao);

	glGenBuffers(1, &screen->model_object.mesh.vbo);
	glBindBuffer(GL_ARRAY_BUFFER, screen->model_object.mesh.vbo);
	glBufferData(GL_ARRAY_BUFFER,
			  screen->model_object.mesh.vertices.count * sizeof(Vertex),
			  (void*)screen->model_object.mesh.vertices.data, GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));

	glEnableVertexAttribArray(1);	
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normals));


	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));

	glEnableVertexAttribArray(3);
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tex_coords));

	glEnableVertexAttribArray(4);
	glVertexAttribIPointer(4, 1, GL_UNSIGNED_INT, sizeof(Vertex), (void*)offsetof(Vertex, flags));


	



	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	glGenVertexArrays(1, &screen->text_object.mesh.vao);
	glBindVertexArray(screen->text_object.mesh.vao);

	glGenBuffers(1, &screen->text_object.mesh.vbo);
	glBindBuffer(GL_ARRAY_BUFFER, screen->text_object.mesh.vbo);
	glBufferData(GL_ARRAY_BUFFER,
			  screen->text_object.mesh.vertices.count * sizeof(Vertex),
			  (void*)screen->text_object.mesh.vertices.data, GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));

	glEnableVertexAttribArray(1);	
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normals));


	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));

	glEnableVertexAttribArray(3);
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tex_coords));

	glEnableVertexAttribArray(4);
	glVertexAttribIPointer(4, 1, GL_UNSIGNED_INT, sizeof(Vertex), (void*)offsetof(Vertex, flags));


	



	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	glGenVertexArrays(1, &screen->water_vao);
	glBindVertexArray(screen->water_vao);

	glGenBuffers(1, &screen->water_vbo);
	glBindBuffer(GL_ARRAY_BUFFER, screen->water_vbo);
	glBufferData(GL_ARRAY_BUFFER,
			  screen->water_verts.count * sizeof(Vertex),
			  (void*)screen->water_verts.data, GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));

	glEnableVertexAttribArray(1);	
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normals));


	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));

	glEnableVertexAttribArray(3);
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tex_coords));

	glEnableVertexAttribArray(4);
	glVertexAttribIPointer(4, 1, GL_UNSIGNED_INT, sizeof(Vertex), (void*)offsetof(Vertex, flags));


	



	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);




}



void screen_decrement_time(Screen* screen, int multiplier)
{

	screen->last_water_level_idx = screen->current_water_level_idx;
	if(screen->current_water_level_idx - (1 * multiplier) < 0)
	{
		fprintf(stderr, "Unable to decrement past this point\n");
		screen->current_water_level_idx = 0;
		return;
	}
	screen->current_water_level_idx -= (1 * multiplier);
	
}


void screen_increment_time(Screen* screen, int multiplier)
{
	screen->last_water_level_idx = screen->current_water_level_idx;
	if(screen->current_water_level_idx + (1 * multiplier) >= screen->limit_water_levels )
	{
		fprintf(stderr, "Unable to increment past this point\n");
		screen->current_water_level_idx = screen->limit_water_levels - 1;
		return;
	}

	screen->current_water_level_idx += (1 * multiplier);
	
}


void screen_manager_set_live(Screen_Manager* manager, bool live)
{
	manager->is_live = live;
}
void screen_update(Screen* screen, u64 current_water_level_idx, float dt)
{


	glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0,0,0));

	//printf("Positions: %f, %f\n", screen->object.rotation.y,screen->object.rotation.z);
 /*   model = glm::rotate(model, glm::radians(screen->object.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::rotate(model, glm::radians(screen->object.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));*/
	//printf("screen object rotation x: %f\n", screen->object.rotation.x);
   /* model = glm::rotate(model, glm::radians(screen->object.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));*/
    screen->model_object.model = model;
//	screen->last_height = screen->station.levels[screen->last_water_level_idx].value.value();
//	screen->current_height = screen->station.levels[screen->current_water_level_idx].value.value();
   // screen->last_height = screen->station.levels[screen->last_water_level_idx].value;

	screen->current_height = screen->station.water_levels.levels[current_water_level_idx].value;

	if(!screen->is_3d)
	{
		float k = 1.0f - expf(-6.0f * dt);
		screen->display_tide += (screen->current_height - screen->display_tide) * k;

	}
	



}

void screen_set_flag(u32 flag);
void screen_render(Screen* screen, Graphics* graphics)
{
	static float time_elasped = 0.0f;
	time_elasped += 0.1f;
    use(&graphics->shader);
	
	if(screen->is_3d)
	{

		glEnable(GL_DEPTH_TEST);
		set_matrix4(&graphics->shader, "model", screen->model_object.model);
		set_matrix4(&graphics->shader, "view", GetViewMatrix(&screen->camera));
		set_matrix4(&graphics->shader, "projection", graphics->projection3d);
		set_int(&graphics->shader, "is3D", 1);
		set_float(&graphics->shader, "uMaxWaterY", screen->model_object.max_water_height);
	}else{

		set_matrix4(&graphics->shader, "projection", graphics->projection2d);
		set_int(&graphics->shader, "is3D", 0);
		set_int(&graphics->shader, "u_texture", 0);

	}
    set_float(&graphics->shader, "uTime", time_elasped);
		


	//TODO: (Dylan) Lerp between the last height and the current height in the shader!!! -- MAYBE??
	if(screen->last_height != screen->current_height)
	{
		set_float(&graphics->shader, "uCurrentTide", screen->current_height);
	}else{
		set_float(&graphics->shader, "uCurrentTide", screen->current_height);
	}
	GLenum err = glGetError();
	if (err != GL_NO_ERROR) 
	{
		printf("GL error before draw: 0x%x\n", err);
	}
	if(screen->is_3d)
	{
		glBindVertexArray(screen->model_object.mesh.vao);
		glDrawArrays(GL_TRIANGLES, 0, screen->model_object.mesh.vertices.count);
	}else{
		glDisable(GL_DEPTH_TEST);

		set_float(&graphics->shader, "uSurfaceLowY",  screen->water_surface_low_y);
		set_float(&graphics->shader, "uSurfaceHighY", screen->water_surface_high_y);
		set_float(&graphics->shader, "uMinTide",      screen->water_min_tide);
		set_float(&graphics->shader, "uMaxTide",      screen->water_max_tide);
		set_float(&graphics->shader, "uDisplayTide",  screen->display_tide);

		glBindVertexArray(screen->water_vao);
		glDrawArrays(GL_TRIANGLES, 0, screen->water_verts.count);
		glBindVertexArray(0);



		glActiveTexture(GL_TEXTURE0);

		glBindTexture(GL_TEXTURE_2D, screen->text_object.texture.texture_id);
		glBindVertexArray(screen->text_object.mesh.vao);
		glDrawArrays(GL_TRIANGLES, 0, screen->text_object.mesh.vertices.count);

		


	


	}
		glBindVertexArray(0);

	if(screen->screen_pos == SCREEN_LEFT_POS)
	{
		ui_push_icon(&ui_manager.active_icon, UI_ICON_DOT_RECT, (Vec2f){0}, 1.0, UI_NIL_FLAG, UI_COLOR_PLAY_BUTTON);
		ui_icon_end();
	}else{
		ui_push_icon(&ui_manager.active_icon, UI_ICON_DOT_RECT, (Vec2f){0}, 1.0, UI_NIL_FLAG, UI_COLOR_DIFFERENT_DAY_BUTTON);
		ui_icon_end();

	}



	Temp_Arena scratch = temp_arena_scratch_get(NULL, 0, 128);

	String16 height_str = string16_lit_fmt(scratch.arena, (char*)"%s %.2f ft", (char*)text_manager_get_text(screen->text_manager,TEXT_CATEGORY_TIDAL_HEIGHT ).string_data, screen->current_height / FT_TO_M);	
	ui_push_text((const char*)height_str.string_data, (Vec2f){10.0f,screen->screen_dimensions.h + 420}, 2.0, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG | UI_TEXT_INCLUDE_RECT_FLAG, 425, 64, (Vec2f){0},UI_COLOR_BACKGROUND);
	ui_text_end();

	/*ui_push_text("3D", (Vec2f){10.0f,screen->screen_dimensions.h}, 2.0, UI_COLOR_MAIN_TEXT, UI_TEXT_RENDER_BOLD_FLAG | UI_TEXT_INCLUDE_RECT_FLAG, 100,64, (Vec2f){0},UI_COLOR_BACKGROUND);
	ui_text_end();*/
	/*String16 labels[2];
	labels[0] = STR16_LIT("ON");
	labels[1] = STR16_LIT("OFF");

	Color text_colors[2] = {[0] = UI_COLOR_WHITE, [1] = UI_COLOR_MAIN_TEXT};*/
/*	ui_push_toggle("3D Toggle",(Vec2f){30.0f,screen->screen_dimensions.h}, (Vec2f){128,64},UI_COLOR_PLAY_BUTTON, UI_COLOR_HIGHEST_TIDE, &screen->is_3d,UI_TOGGLE_LABLED_FLAG, 0.0f, labels, text_colors);    
	ui_toggle_end();*/


	temp_arena_scratch_end(scratch);
	ui_render();


	
	
}


//FIX: 
static void screen_layout(Screen_Manager* screen_manager, float window_w, float window_h)
{
    const float gap     = 0.0f;
    const float panel_w = (window_w - gap) / 2.0f;
    const float panel_h = window_h / 2.0f;


    screen_manager->panel_size.x = panel_w - 3.5f;
    screen_manager->panel_size.y = panel_h -  4.0f;
    screen_manager->right_panel_pos.y = 0.0f;
    screen_manager->left_panel_pos.y = 0.0f;

    screen_manager->left_panel_pos.x = 0;
	screen_manager->right_panel_pos.x = panel_w + 3.5f;

    screen_manager->window_size.x  = window_w;
    screen_manager->window_size.y  = window_h;
}


//TODO: Multithread this code
void screen_manager_init(Screen_Manager* manager, Language_Text_Manager* text_manager, float window_width, float window_height, mat4* projection3d, mat4* projection2d, bool is_live)
{
	manager->initial_capacity = INITIAL_CAPACITY;
	manager->max_water_level_count = 0;
	
	//manager->arena = arena_alloc(MB(100000));
	vec3 from_center = normalize(vec3(-1.02776f, 1.23969f, 0.97337f));

	Orbit_Camera camera = camera_initialize(projection3d, vec3(-8.5f, 6.4f, 12.0f));
	#ifdef WIN32_PLATFORM_ENABLED
		Temp_Arena scratch = temp_arena_scratch_get(NULL, 0, MB(3000));
	#else
		Temp_Arena scratch = temp_arena_scratch_get(NULL, 0, MB(400));
	#endif
	for(u64 idx = 0; idx < manager->initial_capacity; ++idx)
	{
		manager->left_screens[idx] = screen_create(scratch.arena, station_tag_map[idx], station_tag_map[idx].is_live, (s32)idx);
		//manager->left_screens[idx].screen_flag |= SCREEN_IS_3D;
		u64 max_water_level_count = manager->left_screens[idx].limit_water_levels;
		screen_obj_init(&manager->left_screens[idx]);
		//printf("STATION name: %s\n,", manager->screens[idx].tag.name.c_str());

		//printf("STATION tidelevel: %f\n,", manager->screens[idx].initial_height);
		manager->active_count++;
		manager->window_size.x = window_width;
		manager->window_size.y = window_height;


		if(max_water_level_count > manager->max_water_level_count)
			manager->max_water_level_count = max_water_level_count;

	//	printf("Models middle_point: (%f, %f, %f)\n", model_center.x, model_center.y, model_center.z);
		manager->left_screens[idx].model_center = manager->left_screens[idx].model_object.middle_point;
		manager->left_screens[idx].text_manager = text_manager;
	
		camera_look_at(&camera, vec3(manager->left_screens[idx].model_center.x,manager->left_screens[idx].model_center.y, manager->left_screens[idx].model_center.z));
		
	//	camera_frame_sphere(&camera, model_center, 2.1864f, radians(45.0f),
	
//                    (float)window_width / (float)window_height,
  //                  vec3(0.6f, 0.5f, 1.0f), 1.35f);	//manager->screens =;

		manager->left_screens[idx].camera = camera;

	}
	temp_arena_scratch_end(scratch);

//	arena_reset(&manager->arena);
	
	manager->right_idx = STATION_TURKEY_POINT_NEERS_HR;
	manager->left_idx = STATION_THE_BATTERY;


	memcpy(manager->right_screens, manager->left_screens, sizeof(Screen) * MAX_SCREENS);
	manager->left_screens[manager->left_idx].screen_pos = SCREEN_LEFT_POS;
	manager->right_screens[manager->right_idx].screen_pos = SCREEN_RIGHT_POS;


	
	/*screen_layout(&manager->screens[manager->left_idx], window_width, window_height);
	screen_layout(&manager->screens[manager->right_idx], window_width, window_height);*/

	screen_layout(manager, window_width, window_height);


}


void screen_change_left_selected(Screen_Manager* manager, u32 idx)
{
	if(idx >= STATION_AMOUNT)
		return;
	manager->last_left_idx = manager->left_idx;
	manager->left_idx = idx;
	manager->left_screens[manager->left_idx].screen_pos = SCREEN_LEFT_POS;
	manager->left_screens[manager->left_idx].pos = manager->left_panel_pos;
}


void screen_change_right_selected(Screen_Manager* manager, u32 idx)
{
	if(idx >= STATION_AMOUNT)
		return;


	manager->last_right_idx = manager->right_idx;
	manager->right_idx = idx;
	manager->right_screens[manager->right_idx].screen_pos = SCREEN_RIGHT_POS;
	manager->right_screens[manager->right_idx].pos = manager->right_panel_pos;
}


void screen_manager_update(Screen_Manager* manager, u64 current_water_level_idx, float dt)
{
	screen_update(&manager->left_screens[manager->left_idx],   current_water_level_idx, dt);
	screen_update(&manager->right_screens[manager->right_idx], current_water_level_idx, dt);
/*	if(manager->left_screens[manager->left_idx].camera.eyePosition != manager->right_screens[manager->right_idx].camera.eyePosition)
	{
		camera_look_at(&manager->left_screens[manager->left_idx].camera, vec3(manager->left_screens[manager->left_idx].model_center.x,manager->left_screens[manager->left_idx].model_center.y, manager->left_screens[manager->left_idx].model_center.z));

		camera_look_at(&manager->right_screens[manager->right_idx].camera, vec3(manager->right_screens[manager->right_idx].model_center.x,manager->right_screens[manager->right_idx].model_center.y, manager->right_screens[manager->right_idx].model_center.z));
		
	}*/
}

static void screen_render_panel(Screen* screen, Vec4f dims, Graphics* graphics,
                                float current_width, float current_height)
{
	const float bt = 10.0f; // border thickness

	screen->screen_dimensions = dims;
	Vec4f* d = &screen->screen_dimensions;
	if(screen->screen_pos == SCREEN_LEFT_POS)
	{
		ui_init_panel((const char*)screen->tag.name.string_data,
	              (Vec2f){d->x, d->y},
	              (Vec2f){d->w, d->h},
	              bt, UI_BORDER_COLOR_PANEL,
	              UI_PANEL_OPENGL_SURFACE_FLAG | UI_PANEL_SET_BORDER_FLAG,
	              UI_COLOR_PLAY_BUTTON);
	}else{
		ui_init_panel((const char*)screen->tag.name.string_data,
	              (Vec2f){d->x, d->y},
	              (Vec2f){d->w, d->h},
	              bt, UI_BORDER_COLOR_PANEL,
	              UI_PANEL_OPENGL_SURFACE_FLAG | UI_PANEL_SET_BORDER_FLAG,
	              UI_COLOR_DIFFERENT_DAY_BUTTON);


	}

	ui_panel_end();
	ui_render();

	GLint   vx    = (GLint)(d->x + bt);
	GLint   top_y = (GLint)(d->y + bt);
	GLsizei vw    = (GLsizei)(d->w - bt * 2.0f);
	GLsizei vh    = (GLsizei)(d->h - bt * 2.0f);

	if (vw <= 0 || vh <= 0)
		return;

	// top-down Y -> OpenGL bottom-up Y
	GLint gl_y = (GLint)(current_height - (top_y + vh));

	glEnable(GL_SCISSOR_TEST);
	glScissor(vx, gl_y, vw, vh);
	glViewport(vx, gl_y, vw, vh);
	glClearColor(0.05f, 0.08f, 0.12f, 1.0f);

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);
	glDisable(GL_CULL_FACE);

	graphics->projection3d = glm::perspective(glm::radians(45.0f),
	                                        (float)vw / (float)vh, 0.1f, 1000.0f);

	graphics->projection2d = glm::ortho(0.0f, (float)vw, (float)vh, 0.0f, -1.0f, 1.0f);

	screen->screen_dimensions = dims;
	screen_render(screen, graphics);

	glDisable(GL_SCISSOR_TEST);
	glViewport(0, 0, (GLsizei)current_width, (GLsizei)current_height);
}

void screen_manager_render(Screen_Manager* manager, Graphics* graphics,
                           float current_width, float current_height)
{
	if (current_width  != manager->window_size.x ||
	    current_height != manager->window_size.y)
	{
		screen_layout(manager, current_width, current_height);

	}

	glViewport(0, 0, (GLsizei)current_width, (GLsizei)current_height);
	glDisable(GL_DEPTH_TEST);

	Vec4f left_dims  = { manager->left_panel_pos.x,  manager->left_panel_pos.y,
	                     manager->panel_size.x,      manager->panel_size.y };
	Vec4f right_dims = { manager->right_panel_pos.x, manager->right_panel_pos.y,
	                     manager->panel_size.x,      manager->panel_size.y };

	screen_render_panel(&manager->left_screens[manager->left_idx],
	                    left_dims, graphics, current_width, current_height);
	screen_render_panel(&manager->right_screens[manager->right_idx],
	                    right_dims, graphics, current_width, current_height);
}
