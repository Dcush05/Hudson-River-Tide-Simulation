#include "app.h"
#include "grid_renderer.hpp"
#include "platform/platform.h"

App *app;
GridRenderer grid_renderer;

float vertices[] = {                                      // Front face
                    -0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, // Red
                    0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f, 1.0f,
                    0.0f, 0.0f, -0.5f, 0.5f, 0.5f, 1.0f, 0.0f, 0.0f,
                    // Back face
                    -0.5f, -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, // Green
                    0.5f, -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.5f, 0.5f, -0.5f,
                    0.0f, 1.0f, 0.0f, -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
                    // Top face
                    -0.5f, 0.5f, -0.5f, 0.0f, 0.0f, 1.0f, // Blue
                    0.5f, 0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.5f, 0.5f, 0.5f, 0.0f,
                    0.0f, 1.0f, -0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
                    // Bottom face
                    -0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.0f, // Yellow
                    0.5f, -0.5f, -0.5f, 1.0f, 1.0f, 0.0f, 0.5f, -0.5f, 0.5f,
                    1.0f, 1.0f, 0.0f, -0.5f, -0.5f, 0.5f, 1.0f, 1.0f, 0.0f,
                    // Right face
                    0.5f, -0.5f, -0.5f, 1.0f, 0.0f, 1.0f, // Magenta
                    0.5f, 0.5f, -0.5f, 1.0f, 0.0f, 1.0f, 0.5f, 0.5f, 0.5f, 1.0f,
                    0.0f, 1.0f, 0.5f, -0.5f, 0.5f, 1.0f, 0.0f, 1.0f,
                    // Left face
                    -0.5f, -0.5f, -0.5f, 0.0f, 1.0f, 1.0f, // Cyan
                    -0.5f, 0.5f, -0.5f, 0.0f, 1.0f, 1.0f, -0.5f, 0.5f, 0.5f,
                    0.0f, 1.0f, 1.0f, -0.5f, -0.5f, 0.5f, 0.0f, 1.0f, 1.0f};

unsigned int indices[] = {
    0,  1,  2,  2,  3,  0,  // Front
    4,  5,  6,  6,  7,  4,  // Back
    8,  9,  10, 10, 11, 8,  // Top
    12, 13, 14, 14, 15, 12, // Bottom
    16, 17, 18, 18, 19, 16, // Right
    20, 21, 22, 22, 23, 20  // Left
};

// GLuint vao, vbo, ebo;

Application_Loop_Callback_Func_Handle application_loop() {

  while (platform_event_poll(app->get_platform())) {
    printf("Polling");
    if (platform_event_window_dispatch(app->get_platform(), SYS_QUIT)) {
      //	app->get_platform()->platform_handle.platform_window.is_window_open
      //= false;
#if defined(__EMSCRIPTEN__)
      emscripten_cancel_main_loop();
#endif
    }

    if (platform_event_key_handle(app->get_platform(), KEY_A, KEY_PRESSED)) {
      app->r -= 0.05;
      printf("HELLO PRESSING A\n");
    }
    if (platform_event_key_handle(app->get_platform(), KEY_D, KEY_PRESSED)) {

      app->r += 0.05;
      printf("HELLO PRESSING D\n");
    }
    platform_event_end(app->get_platform());
  }
  // app->r += x;
  platform_start_window(app->get_platform());
  glViewport(0, 0, 800, 600);
  glClearColor(app->r, 0.0, 0, 1.0);
  glClear(GL_COLOR_BUFFER_BIT);
  //	return;
  // x++;

  static float time = 0.0f;
  time += 1.0f / 60.0f;

  grid_renderer.update(time);
  grid_renderer.render();

  platform_end_window(app->get_platform());
}

entry_point {
  app = new App(application_loop);
  if (!grid_renderer.initialize()) {
    delete app;
    return 1;
  }
  app->run();

  // Destroy OpenGL resources before destroying the OpenGL context.
  grid_renderer.destroy();
  delete app;
  app = nullptr;

  return 0;
}
