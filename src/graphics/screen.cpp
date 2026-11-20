#include "screen.hpp"
#include "Object.hpp"
#include "Ui.hpp"
#include "graphics.hpp"



static Screen screen_create(Arena* arena, Station_Tag tag)
{
    Screen screen{};
    screen.object = object_init();
    object_generate_from_file(arena, &screen.object, (char*)tag.model_path.string_data);
    screen.tag = tag;
    screen.object.rotation.x = 28.0f;
    object_generate_water(&screen.object, 0.25f, 64, 64);
    screen.screen_flag |= SCREEN_ACTIVE;
    return screen;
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



static void screen_update(Screen* screen)
{
    glm::mat4 model(1.0f);
    model = glm::translate(model, glm::vec3(0.0f, -0.6f, -35.0f));
    model = glm::rotate(model, glm::radians(screen->object.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::rotate(model, glm::radians(screen->object.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(screen->object.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    screen->object.model = model;
}

static void screen_render(Screen* screen, Graphics* graphics, const noaa::TideFrame& frame,
                          int reach, bool available)
{
    use(&graphics->shader);
    glEnable(GL_DEPTH_TEST);
    set_matrix4(&graphics->shader, "projection", graphics->projection);
    set_matrix4(&graphics->shader, "model", screen->object.model);
    set_bool(&graphics->shader, "uHasForecast", available);
    set_float(&graphics->shader, "uCrest", frame.crest[reach]);
    glUniform1fv(glGetUniformLocation(graphics->shader.shader_program, "uTide[0]"),
                 noaa::tide_profile_samples, frame.surface[reach].data());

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


    screen->screen_dimensions.w = panel_w;
    screen->screen_dimensions.h = panel_h;
    screen->screen_dimensions.y = 0.0f;
    screen->screen_dimensions.x = (idx == STATION_THE_BATTERY)
        ? 0
        : panel_w;

    screen->current_window_width  = window_w;
    screen->current_window_height = window_h;
}


//TODO: Multithread this code
void screen_manager_init(Arena* arena, Screen_Manager* manager, float window_width, float window_height)
{
    try {
        noaa::load_tide_forecast(manager->forecast);
    } catch (const std::exception& error) {
        fprintf(stderr, "NOAA forecast unavailable: %s\n", error.what());
    }

    for (const auto station : {STATION_THE_BATTERY, STATION_TURKEY_POINT_NEERS_HR}) {
        Screen* screen = &manager->screens[station];
        *screen = screen_create(arena, station_tag_map[station]);
        screen_obj_init(screen);
        screen_layout(screen, station, window_width, window_height);
    }
}

void screen_manager_update(Screen_Manager* manager, u64 step, float)
{
    manager->selected_step = static_cast<int>(std::min<u64>(step, noaa::tide_steps));
    screen_update(&manager->screens[STATION_THE_BATTERY]);
    screen_update(&manager->screens[STATION_TURKEY_POINT_NEERS_HR]);
}

void screen_manager_render(Screen_Manager* manager, Graphics* graphics, float current_width, float current_height)
{
    const float bt = 10.0f; // border thickness
    for (const auto idx : {STATION_THE_BATTERY, STATION_TURKEY_POINT_NEERS_HR})
    {
        Screen* screen = &manager->screens[idx];
        const int reach = idx == STATION_THE_BATTERY ? 0 : 1;
        if (current_width  != screen->current_window_width ||
            current_height != screen->current_window_height)
        {
            screen_layout(screen, idx, current_width, current_height);
        }

        Vec4f* d = &screen->screen_dimensions;

        glViewport(0, 0, (GLsizei)current_width, (GLsizei)current_height);
        glDisable(GL_DEPTH_TEST);
		//ui_manager.graphics.projection = glm::ortho(0.0f, current_width, 0.0f, current_height, -1.0f, 1.0f);
        ui_init_panel(reach == 0 ? "Lower Hudson view" : "Upriver view",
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
		glScissor(vx, open_gl_bottom_y, vw, vh);
		glViewport(vx, open_gl_bottom_y, vw, vh);	
        glClearColor(0.05f, 0.08f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        graphics->projection = glm::perspective(glm::radians(45.0f),
                                                (float)vw / (float)vh, 0.1f, 1000.0f);

        screen_render(screen, graphics, manager->forecast.frames[manager->selected_step], reach, manager->forecast.available);

        glDisable(GL_SCISSOR_TEST);
        glViewport(0, 0, (GLsizei)current_width, (GLsizei)current_height);
    }
}
