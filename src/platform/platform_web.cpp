#include "platform_web.h"
#include "SDL_events.h"
#include "SDL_mouse.h"
#include "SDL_scancode.h"
#include "SDL_video.h"
#include "platform_events.h"
#include <cstdint>
#include <cstdlib>
#include <emscripten/html5.h>
#include <emscripten/fetch.h>
#include <cassert>
#include <time.h>

struct Event_Glob
{
	Event_State mouse_key_event;
	s32 mouse_wheel_delta;
	bool is_mouse_down;
	
};
Event_Glob global_events;


EM_BOOL mouse_callback(int eventType, const EmscriptenMouseEvent *e, void *userData) {
    fprintf(stderr, "Mouse down at: %d, %d\n", e->canvasX, e->canvasY);

	if (eventType == EMSCRIPTEN_EVENT_MOUSEDOWN) 
	{
		if (e->button == 0) {
			global_events.mouse_key_event = MOUSE_KEY_LPRESS;
			global_events.is_mouse_down = true;
		} else if (e->button == 2) {
			global_events.mouse_key_event = MOUSE_KEY_RPRESS;
			global_events.is_mouse_down = true;
			return EM_TRUE;
		}
	} 
	else if (eventType == EMSCRIPTEN_EVENT_MOUSEUP) 
	{
		if (e->button == 0) {
			global_events.mouse_key_event = MOUSE_KEY_LRELEASED;
			global_events.is_mouse_down = false;
		} else if (e->button == 2) {
			global_events.mouse_key_event = MOUSE_KEY_RRELEASED;
			global_events.is_mouse_down = false;
			return EM_TRUE;
		}
	}else if(eventType == EMSCRIPTEN_EVENT_WHEEL)
	{
		return EM_TRUE;
	}

	

    return EM_FALSE; // Return true if event was handled
}

EM_BOOL mouse_wheel_callback(int eventType, const EmscriptenWheelEvent *e, void *userData) {

	global_events.mouse_wheel_delta = e->deltaY;
	return EM_TRUE;
	
}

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
	window->client_width = w;
	window->client_height = h;

	window->enable_vsync = enable_vsync;
	window->delta_time = 0.0333f;


	emscripten_set_keydown_callback(EMSCRIPTEN_EVENT_TARGET_DOCUMENT, nullptr, 1, nullptr);
	emscripten_set_keyup_callback(EMSCRIPTEN_EVENT_TARGET_DOCUMENT, nullptr, 1, nullptr);


	emscripten_set_mousedown_callback("#canvas", NULL, EM_FALSE, mouse_callback);
	emscripten_set_mouseup_callback("#canvas", NULL, EM_FALSE, mouse_callback);

	emscripten_set_wheel_callback("#canvas", NULL, EM_FALSE, mouse_wheel_callback);
	emscripten_request_fullscreen("#canvas", EM_TRUE);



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
u32 window_get_current_width(Window_Web* window)
{
	u32 width = 0;
	emscripten_get_canvas_element_size("canvas", (int*)&width, NULL);

	printf("WIDTH: %u\n", width);
	window->client_width = width;

	return window->width;
}
u32 window_get_current_height(Window_Web* window)
{
	u32 height = 0;
	emscripten_get_canvas_element_size("canvas", NULL, (int*)&height);
	window->client_height = height;
	return window->client_height;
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
		event->keys[i].key_type = (Event_Key_Type)i;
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
	if(global_events.is_mouse_down)
	{
		if(state == MOUSE_KEY_LPRESS || state == MOUSE_KEY_LRELEASED)
		{ //the case if it is a mouse button being pressed
			if(global_events.mouse_key_event == state)
			{
				event->keys[type].key_state = state; 
				is_active = true;
			}
		}

	}
	event->keys[type].is_active = is_active;
	return is_active;
}
bool event_mouse_movement(Event_Web* event)
{
//	bool is_moving = false;
	SDL_GetMouseState(&event->mouse_pos_x, &event->mouse_pos_y);	
	printf("Mouse pos: %d, %d\n", event->mouse_pos_x, event->mouse_pos_y);
	return true;
}



int event_get_mouse_wheel_delta(Event_Web* event)
{
	event->mouse_wheel_delta = global_events.mouse_wheel_delta;	
	return event->mouse_wheel_delta;
}
void event_end(Event_Web* event)
{ return; }


struct FetchCtx {
    std::string* out;
    bool done = false;
};

static void on_fetch_success(emscripten_fetch_t* fetch)
{
    FetchCtx* c = static_cast<FetchCtx*>(fetch->userData);
    c->out->assign(fetch->data, (size_t)fetch->numBytes);
    c->done = true;
    emscripten_fetch_close(fetch);
}

static void on_fetch_failure(emscripten_fetch_t* fetch)
{
    FetchCtx* c = static_cast<FetchCtx*>(fetch->userData);
    fprintf(stderr, "Fetch failed: %s status=%d\n", fetch->url, fetch->status);
    c->out->clear();
    c->done = true;
    emscripten_fetch_close(fetch);
}


Network_Request_Status make_network_request(String8* url, std::string* response)
{
    std::string u((const char*)url->string_data /*, url->size if not null-terminated */);

    FetchCtx ctx{ response };
	Network_Request_Status status;

    emscripten_fetch_attr_t attr;
    emscripten_fetch_attr_init(&attr);
    strcpy(attr.requestMethod, "GET");
    attr.attributes = EMSCRIPTEN_FETCH_LOAD_TO_MEMORY;   // required, or fetch->data is null
    attr.onsuccess  = on_fetch_success;
    attr.onerror    = on_fetch_failure;
    attr.userData   = &ctx;                              // ctx outlives the request: we wait below
    auto* request = emscripten_fetch(&attr, u.c_str());
    if (!request) return NETWORK_BAD;

    // block until a callback fires (10 s timeout)
    for (int i = 0; !ctx.done && i < 1000; i++)
        emscripten_sleep(10);

    if (!ctx.done) 
	{
		emscripten_fetch_close(request);
		fprintf(stderr, "Fetch timed out: %s\n", u.c_str());
		status = NETWORK_BAD;
	}else{

		status = response->empty() ? NETWORK_BAD : NETWORK_OK;
	}
	return status;



}


EM_JS(char*, get_browser_language, (), {
    var lang = window.navigator.language || 'en-US';
    var lengthBytes = lengthBytesUTF8(lang) + 1;
    var stringOnWasmHeap = _malloc(lengthBytes);
    stringToUTF8(lang, stringOnWasmHeap, lengthBytes);
    return stringOnWasmHeap;
});



Language_ID_Type platform_web_get_language()
{
	//NOTE: (Dylan) This gives a iso 639-1 code that is stored in str, it is formatted as [LANGUAGE]-[REGION], language is stored as two 
	//letters, if it doesnt have a two letter code it will fall back to iso 639-2/T which is a 3 letter code
	char* language_local_code_cstr = get_browser_language();
	Temp_Arena scratch = temp_arena_scratch_get(NULL, 0, 4097);
	String8 language_local_code = string8_lit_fmt(scratch.arena, (char*)"%s", language_local_code_cstr);
	String8* language_code_buffer = string8_split(scratch.arena, language_local_code.string_data, '-');
	printf("Language_id: %s\n", language_code_buffer[0].string_data);
	Language_ID_Type language_id = LANGUAGE_ID_NONE;	
	if (strncmp((char*)language_code_buffer[0].string_data, LANGUAGE_TEXT_ID_ENGLISH, language_code_buffer[0].size) == 0 && LANGUAGE_TEXT_ID_ENGLISH[language_code_buffer[0].size] == '\0')
	{
		language_id = LANGUAGE_ID_ENGISH;
	}if (strncmp((char*)language_code_buffer[0].string_data, LANGUAGE_TEXT_ID_SPANISH, language_code_buffer[0].size) == 0 && LANGUAGE_TEXT_ID_SPANISH[language_code_buffer[0].size] == '\0')
	{
		language_id = LANGUAGE_ID_SPANISH;
		printf("THE LANGUAGE IS SPANISH\n");
	}
	
	temp_arena_scratch_end(scratch);
	free(language_local_code_cstr);
	language_local_code_cstr = NULL;
	return language_id;

}


String16 platform_web_get_time(Arena* arena)
{
    time_t now = time(nullptr);
    struct tm* lt = localtime(&now);
    if (!lt)
    {
        return string16_lit_fmt(arena, "0000-00-00 00:00");
    }

    int year  = lt->tm_year + 1900;
    int month = lt->tm_mon + 1;
    int day   = lt->tm_mday;
    int hour  = lt->tm_hour;
    int min   = lt->tm_min;

    return string16_lit_fmt(arena, "%d-%d-%d %d:%d", year, month, day, hour, min);
}
