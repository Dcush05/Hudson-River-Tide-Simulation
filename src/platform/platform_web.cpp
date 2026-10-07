#include "platform_web.h"
#include "SDL_events.h"
#include "SDL_mouse.h"
#include "SDL_scancode.h"
#include "SDL_video.h"
#include "platform_events.h"
#include <cstdint>
#include <emscripten/html5.h>
#include <cassert>

void window_initialize_web(Window_Web* window, const char* window_name, uint64_t window_flags, uint32_t x, uint32_t y, uint32_t w, uint32_t h, bool enable_vsync)
{
	SDL_SetHint(SDL_HINT_EMSCRIPTEN_KEYBOARD_ELEMENT, "#canvas");
	if(SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		fprintf(stderr, "Unable to initialize SDL: %s", SDL_GetError());
	//	assert(1, "FAILED!");
	}


	window->window_name = window_name;
	window->window_handle = SDL_CreateWindow(window->window_name.c_str(), x,y,w,h, window_flags);
	window->width = w;
	window->height = h;
	window->enable_vsync = enable_vsync;


	emscripten_set_keydown_callback(EMSCRIPTEN_EVENT_TARGET_DOCUMENT, nullptr, 1, nullptr);
	emscripten_set_keyup_callback(EMSCRIPTEN_EVENT_TARGET_DOCUMENT, nullptr, 1, nullptr);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);


	window->gl_context = SDL_GL_CreateContext(window->window_handle);
	if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
        printf("Failed to initialize GLAD\n");
        SDL_GL_DeleteContext(window->gl_context);
        SDL_DestroyWindow(window->window_handle);
        SDL_Quit();
        return;
    }
	SDL_GL_SetSwapInterval(window->enable_vsync);


}
int window_get_current_width(Window_Web* window)
{
/*	int width = 0;
	SDL_GetWindowSize(window->window_handle,&width, NULL);
	window->width = width;*/

	return window->width;
}
int window_get_current_height(Window_Web* window)
{

/*	int height = 0;
	SDL_GetWindowSize(window->window_handle, NULL, &height);
	window->height = height;*/
	return window->height;

}


void window_set_vsync(Window_Web* window, bool enable_vsync)
{
	window->enable_vsync = enable_vsync;
	SDL_GL_SetSwapInterval(window->enable_vsync);

}

void window_start(Window_Web* window)
{
	SDL_GL_MakeCurrent(window->window_handle, window->gl_context);
}

void window_end(Window_Web* window)
{
	SDL_GL_SwapWindow(window->window_handle);
}

void window_destroy(Window_Web* window)
{
	SDL_DestroyWindow(window->window_handle);
	SDL_Quit();
}


void event_initialize(Event_Web* event)
{
	for(int i = 0; i < KEY_AMOUNT; ++i)
	{
		event->keys[i].key_state = KEY_RELEASED;
		event->keys[i].key_type = static_cast<Event_Key_Type>(i);
	}
}


bool event_window_dispatch(Event_Web* event, Event_State state)
{
	bool is_pressed = false;
	if(event->event_handle.type == event_state_translate(state))
	{
		if(event->event_handle.type == SDL_QUIT)
		{
			is_pressed = true;	
		}

		if(event->event_handle.type == SDL_WINDOWEVENT_RESIZED) //FIX: (Dylan) Does not work on web, havent tested for linux
		{
			is_pressed = true;
		}
	}
	return is_pressed;
}



int event_poll(Event_Web* event)
{
	return SDL_PollEvent(&event->event_handle);
}


int event_state_translate(Event_State state)
{
	switch(state)
	{
		case KEY_PRESSED:
			return SDL_KEYDOWN;
		case KEY_RELEASED:
			return SDL_KEYUP;
		case MOUSE_KEY_LPRESS:
			return SDL_MOUSEBUTTONDOWN;
		case MOUSE_KEY_RPRESS:
			return SDL_MOUSEBUTTONUP;
		case MOUSE_KEY_LRELEASED:
			return SDL_MOUSEBUTTONUP;
		case MOUSE_KEY_RRELEASED:
			return SDL_MOUSEBUTTONUP;
		case MOUSE_MOVEMENT:
			return SDL_MOUSEMOTION;
		case SYS_QUIT:
			return SDL_QUIT;
		case SYS_RESIZE:
			return SDL_WINDOWEVENT_RESIZED;
	}
	
}



int event_key_translate(Event_Key_Type key)
{
	switch(key)
	{
		case KEY_A:
			return SDL_SCANCODE_A;
		break;
		case KEY_B:
			return SDL_SCANCODE_B;
		break;
		case KEY_C:
			return SDL_SCANCODE_B;
		break;
		case KEY_D:
			return SDL_SCANCODE_D;
		break;
		case KEY_E:
			return SDL_SCANCODE_E;
		break;
		case KEY_F:
			return SDL_SCANCODE_F;
		break;
		case KEY_G:
			return SDL_SCANCODE_G;
		break;
		case KEY_H:
			return SDL_SCANCODE_H;
		break;
		case KEY_I:
			return SDL_SCANCODE_I;
		break;
		case KEY_J:
			return SDL_SCANCODE_J;
		break;
		case KEY_K:
			return SDL_SCANCODE_K;
		break;
		case KEY_L:
			return SDL_SCANCODE_L;
		break;
		case KEY_M:
			return SDL_SCANCODE_M;
		break;
		case KEY_N:
			return SDL_SCANCODE_N;
		break;
		case KEY_O:
			return SDL_SCANCODE_O;
		break;
		case KEY_P:
			return SDL_SCANCODE_P;
		break;
		case KEY_Q:
			return SDL_SCANCODE_Q;
		break;
		case KEY_R:
			return SDL_SCANCODE_R;
		break;
		case KEY_S:
			return SDL_SCANCODE_S;
		break;
		case KEY_T:
			return SDL_SCANCODE_T;
		break;
		case KEY_U:
			return SDL_SCANCODE_U;
		break;
		case KEY_V:
			return SDL_SCANCODE_V;
		break;
		case KEY_W:
			return SDL_SCANCODE_W;
		break;
		case KEY_X:
			return SDL_SCANCODE_X;
		break;
		case KEY_Y:
			return SDL_SCANCODE_Y;
		break;
		case KEY_Z:
			return SDL_SCANCODE_Z;
		break;
		case KEY_SPACE:
			return SDL_SCANCODE_SPACE;
		break;
		case KEY_TAB:
			return SDL_SCANCODE_TAB;
		break;
		case KEY_LSHIFT:
			return SDL_SCANCODE_LSHIFT;
		break;
		case MOUSE_KEY_LBUTTON:
			return SDL_BUTTON_LEFT;
		break;
		case MOUSE_KEY_RBUTTON:
			return SDL_BUTTON_RIGHT;
		break;
		case MOUSE_KEY_MBUTTON:
			return SDL_BUTTON_MIDDLE;
		break;

	}
}
bool event_key_handle(Event_Web* event, Event_Key_Type type, Event_State state)
{
	bool is_active = false;
	if(event->event_handle.type == event_state_translate(state))
	{
		if(event->event_handle.key.keysym.scancode == event_key_translate(type))
		{
			event->keys[type].key_state = state; 
			is_active = true;
			
		}
	}
	event->keys[type].is_active = is_active;
	return is_active;
}
bool event_mouse_movement(Event_Web* event);
void event_end(Event_Web* event)
{
	printf("Meow\n");
}



