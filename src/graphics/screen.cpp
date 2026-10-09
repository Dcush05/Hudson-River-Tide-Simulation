#include "screen.hpp"
#include "Object.hpp"
#include "graphics.hpp"
#include <windows.h>



#define UI_STARTER_WIDTH 150



Screen screen_create(Station_Tag tag)
{
	Screen new_screen{};
	
	new_screen.object = object_init();;
	object_generate_from_file(&new_screen.object, tag.model_path);

	new_screen.tag = tag;

	new_screen.initial_height = 0.25;
	if(tag.is_live)
	{
		new_screen.station = noaa::get_water_levels(tag.id, "recent");
		new_screen.limit_water_levels = new_screen.station.levels.size() - 1;
		new_screen.current_water_level_idx = new_screen.station.levels.size() - 1;

		if(!new_screen.station.levels.back().value)
		{
			fprintf(stderr, "Failed to retrieve height value data from station...defaulting\n");
		}else {
		//	new_screen.initial_height = new_screen.station.levels[new_screen.current_water_level_idx].value.value();
			//
		    new_screen.initial_height = new_screen.station.levels[new_screen.current_water_level_idx].value;
			//NOTE: (Dylan) Starting at the back index for now
			//new_screen.initial_height = new_screen.station.levels.back().value.value();
		}
	}
	new_screen.current_height = new_screen.initial_height;
	
	//NOTE: Generate water based on initial height
	
	object_generate_water(&new_screen.object, new_screen.initial_height);

	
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
			  screen->object.mesh.vertex_count * sizeof(Vertex),
			  screen->object.mesh.vertices.data(), GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));

	glEnableVertexAttribArray(1);	
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normals));


	glEnableVertexAttribArray(2);
	glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, color));

	glEnableVertexAttribArray(3);
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tex_coords));

	glEnableVertexAttribArray(4);
	glVertexAttribIPointer(4, 1, GL_UNSIGNED_INT, sizeof(Vertex), (void*)offsetof(Vertex, is_water_vertex));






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
//TEST:
static float time_elasped = 0;
void screen_update(Screen* screen, float dt)
{
	time_elasped += dt;

	glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, -0.6f, -35.0f));
    model = glm::rotate(model, glm::radians(screen->object.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::rotate(model, glm::radians(screen->object.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
	//printf("screen object rotation x: %f\n", screen->object.rotation.x);
    model = glm::rotate(model, glm::radians(screen->object.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    screen->object.model = model;

//	screen->last_height = screen->station.levels[screen->last_water_level_idx].value.value();
//	screen->current_height = screen->station.levels[screen->current_water_level_idx].value.value();
    screen->last_height = screen->station.levels[screen->last_water_level_idx].value;
	screen->current_height = screen->station.levels[screen->current_water_level_idx].value;




}

void screen_set_flag(u32 flag);
void screen_render(Screen* screen, Graphics* graphics)
{

    use(&graphics->shader);
	glEnable(GL_DEPTH_TEST);
	set_matrix4(&graphics->shader, "projection", graphics->projection);
    //set_matrix4(&gr, "view", view);
    set_matrix4(&graphics->shader, "model", screen->object.model);
    set_float(&graphics->shader, "uTime", time_elasped);


	//TODO: (Dylan) Lerp between the last height and the current height in the shader!!! -- MAYBE??
	if(screen->last_height != screen->current_height)
	{
		set_float(&graphics->shader, "uCurrentTide", screen->current_height);
	}else{
		set_float(&graphics->shader, "uCurrentTide", screen->current_height);
	}
	glBindVertexArray(screen->object.mesh.vao);
	glDrawArrays(GL_TRIANGLES, 0, screen->object.mesh.vertex_count);
	glBindVertexArray(0);
	
	
}



//TODO: Multithread this code
void screen_manager_init(Screen_Manager* manager, float window_width, float window_height)
{
	manager->initial_capacity = INITIAL_CAPACITY;
	//manager->screens =;
	for(u64 idx = 0; idx < manager->initial_capacity; ++idx)
	{
		manager->screens[idx] = screen_create(station_tag_map[idx]);
		screen_obj_init(&manager->screens[idx]);
		//printf("STATION name: %s\n,", manager->screens[idx].tag.name.c_str());

		//printf("STATION tidelevel: %f\n,", manager->screens[idx].initial_height);
		manager->active_count++;
		manager->screens[idx].current_window_width = window_width;

		manager->screens[idx].current_window_height = window_width;

	}
	//TEST:
	manager->screens[STATION_THE_BATTERY].screen_dimensions.x = UI_STARTER_WIDTH;
	manager->screens[STATION_THE_BATTERY].screen_dimensions.w = window_width / 2;
	manager->screens[STATION_THE_BATTERY].screen_dimensions.h = window_height / 2;
	manager->screens[STATION_THE_BATTERY].screen_dimensions.y = (window_height - manager->screens[STATION_THE_BATTERY].screen_dimensions.h) / 2.0f;
	
	printf("Data for The Battery NY\n");
	for(u64 idx = 0; idx < manager->screens[STATION_THE_BATTERY].limit_water_levels + 1; ++idx)
	{
		printf("Timestamp: %s\n", manager->screens[STATION_THE_BATTERY].station.levels[idx].time.c_str());
	// printf("Water level: %f\n", manager->screens[STATION_THE_BATTERY].station.levels[idx].value.value());
		printf("Water level: %f\n", manager->screens[STATION_THE_BATTERY].station.levels[idx].value);
		
	}

	manager->screens[STATION_TURKEY_POINT_NEERS_HR].screen_dimensions.x = manager->screens[STATION_THE_BATTERY].screen_dimensions.x + (UI_STARTER_WIDTH * 2);
	manager->screens[STATION_TURKEY_POINT_NEERS_HR].screen_dimensions.w = window_width / 2;
	manager->screens[STATION_TURKEY_POINT_NEERS_HR].screen_dimensions.h = window_height / 2;
	manager->screens[STATION_TURKEY_POINT_NEERS_HR].screen_dimensions.y = (window_height - manager->screens[STATION_TURKEY_POINT_NEERS_HR].screen_dimensions.h) / 2.0f;
	printf("Data for The Turkey Point NY\n");
	for(u64 idx = 0; idx < manager->screens[STATION_TURKEY_POINT_NEERS_HR].limit_water_levels + 1; ++idx)
	{
		printf("Timestamp: %s\n", manager->screens[STATION_TURKEY_POINT_NEERS_HR].station.levels[idx].time.c_str());
		//printf("Water level: %f\n", manager->screens[STATION_TURKEY_POINT_NEERS_HR].station.levels[idx].value.value());

		printf("Water level: %f\n", manager->screens[STATION_TURKEY_POINT_NEERS_HR].station.levels[idx].value);

		
	}
//	exit(0);






/*	manager->screens[STATION_THE_BATTERY].screen_dimensions.x = 0;
	manager->screens[STATION_THE_BATTERY].screen_dimensions.w = window_width;
	manager->screens[STATION_THE_BATTERY].screen_dimensions.h = window_height;
	manager->screens[STATION_THE_BATTERY].screen_dimensions.y = 0;*/


	//manager->next_screen = manager->screens[0];
	//manager->last_last = manager->screens[1];
}

void screen_manager_update(Screen_Manager* manager, float dt)
{
	for(u64 idx = 0; idx < manager->active_count; ++idx)
	{
		if(!manager->screens[idx].tag.is_live)
			continue;
		if(idx == STATION_THE_BATTERY || idx == STATION_TURKEY_POINT_NEERS_HR)
		{

			screen_update(&manager->screens[idx], dt);
		}
	}
}

void screen_manager_render(Screen_Manager* manager, Graphics* graphics, float current_width, float current_height)
{
	for (u64 idx = 0; idx < manager->active_count; ++idx)
	{
		Screen* screen = &manager->screens[idx];

		if (!screen->tag.is_live)
			continue;

		if (idx == STATION_THE_BATTERY || idx == STATION_TURKEY_POINT_NEERS_HR)
		{
			if (current_width != screen->current_window_width || current_height != screen->current_window_height)
			{
				float half_width  = current_width / 2.0f;
				float half_height = current_height / 2.0f;

				screen->screen_dimensions.w = half_width;
				screen->screen_dimensions.h = half_height;

				screen->screen_dimensions.y = (current_height - half_height) / 2.0f;

				if (idx == STATION_THE_BATTERY)
				{
					screen->screen_dimensions.x = 0.0f;
				}
				else 
				{
					screen->screen_dimensions.x = half_width;
				}

				screen->current_window_width  = current_width;
				screen->current_window_height = current_height;
			}

			glViewport(
				(GLint)screen->screen_dimensions.x,
				(GLint)screen->screen_dimensions.y,
				(GLsizei)screen->screen_dimensions.w,
				(GLsizei)screen->screen_dimensions.h
			);

			screen_render(screen, graphics);
		}
	}
}



