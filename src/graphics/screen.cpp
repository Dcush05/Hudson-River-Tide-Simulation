#include "screen.hpp"
#include "Camera.hpp"
#include "Graphics.hpp"
#include "Object.hpp"
#include "Ui.hpp"
#include "glm/ext/vector_float3.hpp"
#include "graphics.hpp"



#define UI_STARTER_WIDTH 100


//TODO: Implement live vs static calculations at some point
String16 test[MAX_TIMESTAMP_STR_COUNT] = {[0] = STR16_LIT("12am"),[1] = STR16_LIT("6am"),[2] = STR16_LIT("12pm"),[3] = STR16_LIT("6pm"), [4] = STR16_LIT("12am") };

Screen screen_create(Arena* arena, Station_Tag tag, bool is_live)
{
	Screen new_screen{};
	
	new_screen.object = object_init();;
	object_generate_from_file(arena,&new_screen.object, (char*)tag.model_path.string_data);
	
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
	new_screen.current_height = new_screen.initial_height;



	//NOTE: This is only for our demo, we should want a better implementation in future versions of this application
	if(tag.is_live)
	{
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
		}else
		{

				//new_screen.timestamp_manager.timestamp_str[new_screen.timestamp_manager.count] = STR16_LIT("Midnight");
		}
	}
	
	
	//NOTE: Generate limits based on grass
	object_generate_water_limits(&new_screen.object);

	
	new_screen.screen_flag |= SCREEN_ACTIVE;
	return new_screen;
}


void screen_obj_init(Screen* screen)
{
	glGenVertexArrays(1, &screen->object.mesh.vao);
	glBindVertexArray(screen->object.mesh.vao);

	glGenBuffers(1, &screen->object.mesh.vbo);
	glBindBuffer(GL_ARRAY_BUFFER, screen->object.mesh.vbo);
	glBufferData(GL_ARRAY_BUFFER,
			  screen->object.mesh.vertices.count * sizeof(Vertex),
			  (void*)screen->object.mesh.vertices.data, GL_STATIC_DRAW);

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
    screen->object.model = model;
//	screen->last_height = screen->station.levels[screen->last_water_level_idx].value.value();
//	screen->current_height = screen->station.levels[screen->current_water_level_idx].value.value();
   // screen->last_height = screen->station.levels[screen->last_water_level_idx].value;
	screen->current_height = screen->station.water_levels.levels[current_water_level_idx].value;




}

void screen_set_flag(u32 flag);
void screen_render(Screen* screen, Graphics* graphics)
{
	static float time_elasped = 0.0f;
	time_elasped += 0.1f;
    use(&graphics->shader);
	glEnable(GL_DEPTH_TEST);
	set_matrix4(&graphics->shader, "projection", graphics->projection);
	
	//TODO: No global camera you must have it local to the screen but adjust the values at the same time
	//screen->camera.RotateVertical(time, 0.17);
    //set_matrix4(&gr, "view", view);
    set_matrix4(&graphics->shader, "model", screen->object.model);
	set_matrix4(&graphics->shader, "view", GetViewMatrix(&screen->camera));
    set_float(&graphics->shader, "uTime", time_elasped);
	set_float(&graphics->shader, "uMaxWaterY", screen->object.max_water_height);
	


	//TODO: (Dylan) Lerp between the last height and the current height in the shader!!! -- MAYBE??
	if(screen->last_height != screen->current_height)
	{
		set_float(&graphics->shader, "uCurrentTide", screen->current_height);
	}else{
		set_float(&graphics->shader, "uCurrentTide", screen->current_height);
	}
	GLenum err = glGetError();
if (err != GL_NO_ERROR) {
    printf("GL error before draw: 0x%x\n", err);
}
	glBindVertexArray(screen->object.mesh.vao);

	glDrawArrays(GL_TRIANGLES, 0, screen->object.mesh.vertices.count);

	glBindVertexArray(0);
	
	
}


//FIX: 
static void screen_layout(Screen* screen, u64 idx, float window_w, float window_h)
{
    const float gap     = 0.0f;
    const float panel_w = (window_w - gap) / 2.0f;
    const float panel_h = window_h / 2.0f;


    screen->screen_dimensions.w = panel_w - 3.5f;
    screen->screen_dimensions.h = panel_h -  4.0f;
    screen->screen_dimensions.y = 0.0f;
    screen->screen_dimensions.x = (idx == STATION_THE_BATTERY)
        ? 0
        : panel_w + 3.5f;

    screen->current_window_width  = window_w;
    screen->current_window_height = window_h;
}


//TODO: Multithread this code
void screen_manager_init(Screen_Manager* manager, float window_width, float window_height, mat4* projection, bool is_live)
{
	manager->initial_capacity = INITIAL_CAPACITY;
	manager->max_water_level_count = 0;
	//manager->arena = arena_alloc(MB(100000));
	vec3 from_center = normalize(vec3(-1.02776f, 1.23969f, 0.97337f));

	Orbit_Camera camera = camera_initialize(projection, vec3(-8.5f, 6.4f, 12.0f));
	Temp_Arena scratch = temp_arena_scratch_get(NULL, 0, MB(3000));
	for(u64 idx = 0; idx < manager->initial_capacity; ++idx)
	{
		//if(station_tag_map[idx].is_live == false)
		//	continue;
		manager->screens[idx] = screen_create(scratch.arena, station_tag_map[idx], is_live);
		u64 max_water_level_count = manager->screens[idx].limit_water_levels;
		screen_obj_init(&manager->screens[idx]);
		//printf("STATION name: %s\n,", manager->screens[idx].tag.name.c_str());

		//printf("STATION tidelevel: %f\n,", manager->screens[idx].initial_height);
		manager->active_count++;
		manager->screens[idx].current_window_width = window_width;

		manager->screens[idx].current_window_height = window_height;
		if(max_water_level_count > manager->max_water_level_count)
			manager->max_water_level_count = max_water_level_count;

		const vec3 model_center(manager->screens[idx].object.middle_point.x,manager->screens[idx].object.middle_point.y, manager->screens[idx].object.middle_point.z); //[cite: 1]
		printf("Models middle_point: (%f, %f, %f)\n", model_center.x, model_center.y, model_center.z);
		camera_look_at(&camera, model_center);
		
	//	camera_frame_sphere(&camera, model_center, 2.1864f, radians(45.0f),
	
//                    (float)window_width / (float)window_height,
  //                  vec3(0.6f, 0.5f, 1.0f), 1.35f);	//manager->screens =;

		manager->screens[idx].camera = camera;

	}
	temp_arena_scratch_end(scratch);
//	arena_reset(&manager->arena);
	
	//TEST:
	screen_layout(&manager->screens[STATION_THE_BATTERY], STATION_THE_BATTERY, window_width, window_height);
	screen_layout(&manager->screens[STATION_TURKEY_POINT_NEERS_HR], STATION_TURKEY_POINT_NEERS_HR, window_width, window_height);



	printf("Data for The Battery NY\n");
	for(u64 idx = 0; idx < manager->screens[STATION_THE_BATTERY].limit_water_levels + 1; ++idx)
	{
	//	printf("Timestamp: %s\n", manager->screens[STATION_THE_BATTERY].station.water_levels.levels[idx].time.string_data);
	// printf("Water level: %f\n", manager->screens[STATION_THE_BATTERY].station.levels[idx].value.value());
	//	printf("Water level: %f\n", manager->screens[STATION_THE_BATTERY].station.water_levels.levels[idx].value);
		
	}

	printf("Data for The Turkey Point NY\n");
	for(u64 idx = 0; idx < manager->screens[STATION_TURKEY_POINT_NEERS_HR].limit_water_levels + 1; ++idx)
	{
	///	printf("Timestamp: %s\n", manager->screens[STATION_TURKEY_POINT_NEERS_HR].station.water_levels.levels[idx].time.string_data);
		//printf("Water level: %f\n", manager->screens[STATION_TURKEY_POINT_NEERS_HR].station.levels[idx].value.value());

	//	printf("Water level: %f\n", manager->screens[STATION_TURKEY_POINT_NEERS_HR].station.water_levels.levels[idx].value);

		
	}
//	exit(0);






/*	manager->screens[STATION_THE_BATTERY].screen_dimensions.x = 0;
	manager->screens[STATION_THE_BATTERY].screen_dimensions.w = window_width;
	manager->screens[STATION_THE_BATTERY].screen_dimensions.h = window_height;
	manager->screens[STATION_THE_BATTERY].screen_dimensions.y = 0;*/


	//manager->next_screen = manager->screens[0];
	//manager->last_last = manager->screens[1];
}

void screen_manager_update(Screen_Manager* manager, u64 current_water_level_idx, float dt)
{
	

	
	for(u64 idx = 0; idx < manager->initial_capacity; ++idx)
	{
		if(!manager->screens[idx].tag.is_live)
			continue;
		if(idx == STATION_THE_BATTERY || idx == STATION_TURKEY_POINT_NEERS_HR)
		{

			screen_update(&manager->screens[idx], current_water_level_idx, dt);
		}
	}
}


void screen_manager_render(Screen_Manager* manager, Graphics* graphics, float current_width, float current_height)
{
    const float bt = 10.0f; // border thickness
	static float test = 0.0;
	test += 0.2;
	//FIX: do manager->acctive_count instead
    for (u64 idx = 0; idx < manager->active_count; ++idx)
    {
        Screen* screen = &manager->screens[idx];

        if (!screen->tag.is_live)
            continue;

        if (idx != STATION_TURKEY_POINT_NEERS_HR && idx != STATION_THE_BATTERY)
            continue;

        if (current_width  != screen->current_window_width ||
            current_height != screen->current_window_height)
        {
            screen_layout(screen, idx, current_width, current_height);
        }

        Vec4f* d = &screen->screen_dimensions;
		float offset_y = 40;

		float offset_x = 15;

        glViewport(0, 0, (GLsizei)current_width, (GLsizei)current_height);
        glDisable(GL_DEPTH_TEST);
	//	String8 panel_name = string8_lit_fmt(scratch, (char*)"Screen %zu", idx);
		//ui_manager.graphics.projection = glm::ortho(0.0f, current_width, 0.0f, current_height, -1.0f, 1.0f);
        ui_init_panel((const char*)screen->tag.name.string_data,
                      (Vec2f){d->x, d->y},
                      (Vec2f){d->w, d->h},
                      bt, UI_BORDER_COLOR_PANEL, UI_PANEL_OPENGL_SURFACE_FLAG | UI_PANEL_SET_BORDER_FLAG, UI_BORDER_COLOR_PANEL);
        ui_panel_end();
        ui_render();


		// 2. OpenGL Viewport / Scissor Calculation
		GLint   vx = (GLint)(d->x + bt);
		GLint   top_y = (GLint)(d->y + bt); // Top-down Y coordinate
		GLsizei vw = (GLsizei)(d->w - bt * 2.0f);
		GLsizei vh = (GLsizei)(d->h - bt * 2.0f);

		// Convert top-down Y to OpenGL's bottom-up Y coordinate space
		GLint open_gl_bottom_y = (GLint)(current_height - (top_y + vh));

		glEnable(GL_SCISSOR_TEST);
	//	printf("%d\n", vw);
		glScissor(vx, open_gl_bottom_y, vw, vh);
		glViewport(vx, open_gl_bottom_y, vw, vh);	
        glClearColor(0.05f, 0.08f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        graphics->projection = glm::perspective(glm::radians(45.0f),
                                                (float)vw / (float)vh, 0.1f, 1000.0f);
	//	glDisable(GL_CULL_FACE);


		glDisable(GL_CULL_FACE);
        screen_render(screen, graphics);

        glDisable(GL_SCISSOR_TEST);
        glViewport(0, 0, (GLsizei)current_width, (GLsizei)current_height);
    }
}
