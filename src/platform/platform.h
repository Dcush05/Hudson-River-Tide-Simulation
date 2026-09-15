#pragma once

#if defined(_WIN32) && !defined(__EMSCRIPTEN__)
#include "platform_win32.h"
#include <glad/glad.h>
typedef Platform_Win32 Platform_Handle;
#define WIN32_PLATFORM_ENABLED 1;
typedef void Application_Loop_Callback_Func_Handle;
#elif __EMSCRIPTEN__
#include "platform_web.h"
typedef Platform_Web Platform_Handle;
#define WEB_PLATFORM_ENABLED 1;
typedef void Application_Loop_Callback_Func_Handle; // return type, always void
typedef em_callback_func
    Platform_Web_Main_Loop_Fn; // separate: for emscripten_set_main_loop

#else

#endif

constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 600;

typedef Application_Loop_Callback_Func_Handle (*Application_Loop_Callback)();

struct Platform {
  Platform_Handle platform_handle;
  Application_Loop_Callback loop;
};

// void platform_initialize(Platform* platform, Application_loop_Callback
// application_loop);
void platform_window_initialize(Platform *platform,
                                Application_Loop_Callback loop_callback);
void platform_window_set_vsync(Platform *platform, bool enable_vsync);
void platform_run_application_loop(Platform *platform);
void platform_start_window(Platform *platform);
void platform_end_window(Platform *platform);
void platform_destroy_window(Platform *platform);

int platform_event_poll(Platform *platform);
bool platform_event_window_dispatch(Platform *platform, Event_State state);
bool platform_event_key_handle(Platform *platform, Event_Key_Type type,
                               Event_State state);
int platform_event_state_translate(Event_State state);
int platform_event_key_translate(Event_Key_Type key);
bool platform_event_mouse_movement(Platform *platform);
void platform_event_end(Platform *platform);
