#include "platform.h"

void platform_window_initialize(Platform *platform,
                                Application_Loop_Callback loop_callback) {
#ifdef _WIN32
  // TODO:(Dylan): Too lazy but in the future Properly have the window centered
  window_initialize_win32(&platform->platform_handle.platform_window,
                          "Hudson River Tide Simulation", 500, 250,
                          WINDOW_WIDTH, WINDOW_HEIGHT, true,
                          platform->platform_handle.h_instance);

  event_initialize(&platform->platform_handle.platform_event);
#elif __EMSCRIPTEN__
  window_initialize_web(&platform->platform_handle.platform_window,
                        "Hudson River Tide Simulation",
                        SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL,
                        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                        WINDOW_WIDTH, WINDOW_HEIGHT, true);

  event_initialize(&platform->platform_handle.platform_event);
#endif

  platform->loop = loop_callback;
}

void platform_window_set_vsync(Platform *platform, bool enable_vsync) {
  window_set_vsync(&platform->platform_handle.platform_window, enable_vsync);
}

void platform_run_application_loop(Platform *platform) {
#if defined(_WIN32) && !defined(__EMSCRIPTEN__)
  while (platform->platform_handle.platform_window.is_window_open) {
    // platform_start_window(platform);
    platform->loop();
    // platform_end_window(platform);
  }

#elif defined(WEB_PLATFORM_ENABLED)

  //	platform_start_window(platform);
  emscripten_set_main_loop(platform->loop, 0, 1);
#endif
}
void platform_start_window(Platform *platform) {
  window_start(&platform->platform_handle.platform_window);
}
void platform_end_window(Platform *platform) {
  window_end(&platform->platform_handle.platform_window);
}
void platform_destroy_window(Platform *platform) {
  window_destroy(&platform->platform_handle.platform_window);
}

int platform_event_poll(Platform *platform) {
  return event_poll(&platform->platform_handle.platform_event);
}

bool platform_event_window_dispatch(Platform *platform, Event_State state) {
  const bool handled =
      event_window_dispatch(&platform->platform_handle.platform_event, state);
#if defined(_WIN32) && !defined(__EMSCRIPTEN__)
  if (handled && state == SYS_QUIT)
    platform->platform_handle.platform_window.is_window_open = false;
#endif
  return handled;
}

bool platform_event_key_handle(Platform *platform, Event_Key_Type type,
                               Event_State state) {
  return event_key_handle(&platform->platform_handle.platform_event, type,
                          state);
}

void platform_event_end(Platform *platform) {
  event_end(&platform->platform_handle.platform_event);
}
