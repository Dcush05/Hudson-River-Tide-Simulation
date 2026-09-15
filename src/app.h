#pragma once

#include "platform/platform.h"
#include "platform/platform_events.h"

class App {
public:
  float r{};
  float g{};
  float b{};
  App(Application_Loop_Callback app_loop) {

    platform_window_initialize(&_platform, app_loop);
  }

  ~App() { platform_destroy_window(&_platform); }

  App(const App &) = delete;
  App &operator=(const App &) = delete;

  App(App &&other) noexcept = default;
  App &operator=(App &&other) noexcept = default;

  void run() {
    /*	while(event_poll(&_platform.platform_handle.platform_event))
            {
                    event_end(&_platform.platform_handle.platform_event);
            }*/

    printf("Before run loop");
    platform_run_application_loop(&_platform);
  }

  Platform *get_platform() { return &_platform; }

private:
  Platform _platform{};
};
