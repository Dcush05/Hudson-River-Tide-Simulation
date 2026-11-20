#include "app.h"
#include "glm/ext/matrix_clip_space.hpp"
#include "graphics/Ui.hpp"
#include "language_table.hpp"
#include "platform/platform.h"
#include "graphics/graphics.hpp"
#include "platform/platform_events.h"
#include "graphics/screen.hpp"
#include "utils.h"
#include "config.h"
#include <chrono>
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
Texture icons_texture;
uint32_t current_window_height = 0;
float ui_delta_time = 0;
Application_Loop_Callback_Func_Handle application_loop()
{

	float current_rotation_x = 0.0f;
	float current_rotation_y =  0.0f;
	static float test = 0.0;
	test += 0.25;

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

		}

		if(platform_event_key_handle(app->get_platform(), KEY_E, KEY_PRESSED))
		{

			text_manager_change_language(&text_manager, LANGUAGE_TEXT_SPANISH);



		}
		platform_event_end(app->get_platform());
#ifdef WIN32_PLATFORM_ENABLED
		// Sample both transitions even when a click starts and ends in one frame.
		ui_events(app->get_platform());
#endif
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
    const auto now = std::chrono::steady_clock::now();
    static auto previous_frame = now;
    ui_delta_time = std::chrono::duration<float>(now - previous_frame).count();
    previous_frame = now;
    const float panel_width = current_window_width * 0.5f;
    const float panel_height = current_window_height * 0.5f;
    const float scale = std::clamp(panel_width / 400.0f, 0.48f, 0.95f);
    const float line_height = 26.0f * scale;
    static bool playing = false;
    static bool fast = false;
    const auto& forecast = screen_manager.forecast;
    char time_line[128];
    char crest_lines[noaa::reach_count][128];
    char height_lines[noaa::tide_gauge_count][128];
    char observation_lines[noaa::reach_count][128];

    auto text_line = [&](const char* text, float y, float size = 1.0f) {
        ui_row_set(UI_ALIGNMENT_LEFT, Vec2f{12, y}, 0, 0.5f);
        ui_push_text(text, Vec2f{0, 0}, scale * size, UI_COLOR_MAIN_TEXT);
        ui_text_end();
        ui_row_end();
    };

    ui_init_panel("Forecast controls", Vec2f{0, panel_height}, Vec2f{panel_width, panel_height},
                  3.65f, UI_COLOR_PANEL, UI_PANEL_SET_BORDER_FLAG | UI_PANEL_STATIC_FLAG, UI_BORDER_COLOR_PANEL);
    text_line((const char*)text_manager_get_text(&text_manager, TEXT_CATEGORY_TIME_TRAVEL_PANEL).string_data, 10, 1.15f);
    if (forecast.available) {
        ui_row_set(UI_ALIGNMENT_LEFT, Vec2f{12, 10 + line_height}, 0, 0.5f);
        value = std::clamp<s64>(
            ui_push_slider("Forecast time", Vec2f{0, 0}, Vec2f{panel_width - 30, 24}, UI_COLOR_LIGHT_BLUE,
                           Vec2i{0, noaa::tide_steps}, playing, &value, UI_SLIDER_AT_START_FLAG,
                           fast ? 1.0f / 12.0f : 1.0f / 24.0f),
            0, noaa::tide_steps);
        ui_slider_end();
        ui_row_end();

        ui_row_set(UI_ALIGNMENT_LEFT, Vec2f{12, 41 + line_height}, 0, 0.5f);
        ui_row_set_item_margin(8);
        auto playback_button = [&](const char* id, Vec4f icon) {
            const bool pressed = ui_push_button(id, {0, 0}, {40, 32}, UI_COLOR_PANEL,
                                                UI_BORDER_COLOR_PANEL, UI_NIL_FLAG, 2.0f);
            ui_push_icon(&icons_texture, icon, {5, 3}, 0.65f, UI_NIL_FLAG, UI_COLOR_BLACK);
            ui_button_end();
            return pressed;
        };
        if (playback_button("Previous forecast step", UI_ICON_BACKWARD_RECT))
            value = (std::max)(s64{0}, value - 1);
        if (playback_button("Play or pause forecast", playing ? UI_ICON_PAUSE_RECT : UI_ICON_PLAY_RECT))
            playing = !playing;
        if (playback_button("Next forecast step", UI_ICON_FORWARD_RECT))
            value = (std::min)(s64{noaa::tide_steps}, value + 1);
        const String16 speeds[] = {STR16_LIT("1x"), STR16_LIT("2x")};
        Color speed_colors[] = {UI_COLOR_BLACK, UI_COLOR_BLACK};
        ui_push_toggle("Forecast playback speed", {0, 0}, {56, 26}, UI_COLOR_PLAY_BUTTON,
                       UI_COLOR_HIGHEST_TIDE, &fast, UI_TOGGLE_LABLED_FLAG, 0, speeds, speed_colors);
        ui_toggle_end();
        ui_row_end();

        const int minutes_ahead = value * noaa::tide_step_minutes;
        char timestamp[32];
        noaa::format_utc(forecast.start_minute + minutes_ahead, "%b %d %H:%M UTC", timestamp, sizeof(timestamp));
        std::snprintf(time_line, sizeof(time_line), "+%dh %02dm  |  %s", minutes_ahead / 60, minutes_ahead % 60, timestamp);
        text_line(time_line, 78 + line_height);
        text_line("Click or drag | Speed toggle: 1x / 2x", 78 + 2 * line_height, 0.9f);

        const auto& frame = forecast.frames[value];
        for (int reach = 0; reach < noaa::reach_count; ++reach) {
            const int segment = frame.crest_segment[reach];
            auto& line = crest_lines[reach];
            if (segment >= 0)
                std::snprintf(line, sizeof(line), "%s crest: %s to %s", reach == 0 ? "Left" : "Right",
                              noaa::tide_gauges[segment].name, noaa::tide_gauges[segment + 1].name);
            else
                std::snprintf(line, sizeof(line), "%s view: no crest in range", reach == 0 ? "Left" : "Right");
            text_line(line, 78 + (3 + reach) * line_height, 0.9f);
        }
        text_line("Left: Battery to Beacon  |  Right: Beacon to Turkey Point",
                  78 + 5 * line_height, 0.75f);
    } else {
        text_line("NOAA forecast unavailable. Reopen to retry.", 10 + line_height, 0.9f);
    }
    ui_panel_end();

    ui_init_panel("Station levels", Vec2f{panel_width, panel_height}, Vec2f{panel_width, panel_height},
                  3.65f, UI_COLOR_PANEL, UI_PANEL_SET_BORDER_FLAG | UI_PANEL_STATIC_FLAG, UI_BORDER_COLOR_PANEL);
    text_line("Station heights (m above local MLLW)", 10, 1.05f);
    if (forecast.available) {
        const auto& frame = forecast.frames[value];
        for (int gauge = 0; gauge < noaa::tide_gauge_count; ++gauge) {
            auto& line = height_lines[gauge];
            std::snprintf(line, sizeof(line), "%s  %.2f m predicted",
                          noaa::tide_gauges[gauge].name, frame.station_heights[gauge]);
            text_line(line, 10 + (1 + gauge) * line_height, 0.9f);
        }
        for (int reach = 0; reach < noaa::reach_count; ++reach) {
            const int gauge = reach == 0 ? 0 : noaa::tide_gauge_count - 1;
            const auto& latest = forecast.observations[reach];
            auto& line = observation_lines[reach];
            if (latest.minute > 0) {
                char timestamp[32];
                noaa::format_utc(latest.minute, "%b %d %H:%M UTC", timestamp, sizeof(timestamp));
                std::snprintf(line, sizeof(line), "%s  %.2f m observed  %s",
                              noaa::tide_gauges[gauge].name, latest.metres, timestamp);
            } else {
                std::snprintf(line, sizeof(line), "%s observation unavailable", noaa::tide_gauges[gauge].name);
            }
            text_line(line, 10 + (5 + reach) * line_height, 0.82f);
        }
    }
    bool english = text_manager.current_language == LANGUAGE_TEXT_ENGLISH;
    const String16 languages[] = {STR16_LIT("EN"), STR16_LIT("ES")};
    Color language_colors[] = {UI_COLOR_BLACK, UI_COLOR_BLACK};
    ui_row_set(UI_ALIGNMENT_LEFT, Vec2f{12, 18 + 7 * line_height}, 0, 0.5f);
    ui_push_toggle("Language", {0, 0}, {96, 26}, UI_COLOR_PLAY_BUTTON,
                   UI_COLOR_HIGHEST_TIDE, &english, UI_TOGGLE_LABLED_FLAG, 0, languages, language_colors);
    ui_toggle_end();
    ui_row_end();
    text_manager_change_language(&text_manager, english ? LANGUAGE_TEXT_ENGLISH : LANGUAGE_TEXT_SPANISH);
    ui_panel_end();

	ui_render();
	//	graphics_update(&graphics);
//	graphics_render(&graphics);
	screen_manager_update(&screen_manager, value, ui_delta_time);
    screen_manager_render(&screen_manager, &graphics, current_window_width, current_window_height);

	ui_flush();

/*	platform_start_window(app->get_platform());
	glClearColor(0.0, 0.0,0,1.0);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);


	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);*/

	platform_end_window(app->get_platform());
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
	static float ui_delta_time = 0;
    ui_manager_init(&current_window_width, &current_window_height, &ui_delta_time);
    icons_texture = texture_init("assets/icons.png", TEXTURE_2D);
	screen_manager_init(&app->global_app_arena, &screen_manager,app->get_platform()->platform_handle.platform_window.client_width, app->get_platform()->platform_handle.platform_window.client_height);

	app->run();
	delete app;
	app = nullptr;

	return 0;
}



