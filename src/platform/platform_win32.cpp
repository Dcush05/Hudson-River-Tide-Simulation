#include "platform_win32.h"
#include "platform_events.h"
#include "platform_language.h"
#include <consoleapi.h>
#include <profileapi.h>
#include <winerror.h>
#include <winnls.h>
#include <winnt.h>
#include <winuser.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h> 
#include <cassert>
#include <curl/curl.h>
#include "platform_language.h"
extern global_win32_event_state global_events;
LRESULT CALLBACK WindowProc(HWND hwnd, UINT u_msg, WPARAM w_param, LPARAM l_param)
{

	POINT p;
	switch(u_msg)
	{
		case WM_CLOSE:
			PostQuitMessage(0);
		break;
		case WM_ACTIVATE:
		//	if(LOWORD(w_param) == WA_INACTIVE)
		//		restore_mouse();
	//		else
	//			hide_and_confine_mouse(hwnd);	
		break;
		case WM_SIZE:
			global_events.window_resize = true;
		break;
		case WM_LBUTTONDOWN:
	//		SetCapture(hwnd);
			global_events.lmouse_pressed = true;
			global_events.lmouse_released = false;
			GetCursorPos(&p);
			ScreenToClient(hwnd, &p);
			global_events.mouse_pos.x = p.x;
			global_events.mouse_pos.y = p.y;

		break;
		case WM_LBUTTONUP:
	//		ReleaseCapture();
			
			global_events.lmouse_pressed = false;
			global_events.lmouse_released = true;
			GetCursorPos(&p);
			ScreenToClient(hwnd, &p);
			global_events.mouse_pos.x = p.x;
			global_events.mouse_pos.y = p.y;


		break;
		case WM_RBUTTONDOWN:
	//		SetCapture(hwnd);
			global_events.rmouse_pressed = true;
			global_events.rmouse_released = false;
			GetCursorPos(&p);
			ScreenToClient(hwnd, &p);
			global_events.mouse_pos.x = p.x;
			global_events.mouse_pos.y = p.y;


		break;
		case WM_RBUTTONUP:
	//		ReleaseCapture();
			//
			global_events.rmouse_pressed = false;
			global_events.rmouse_released = true;
			GetCursorPos(&p);
			ScreenToClient(hwnd, &p);
			global_events.mouse_pos.x= p.x;
			global_events.mouse_pos.y= p.y;

		break;
		
		case WM_MOUSEMOVE:
		//	x_pos = GET_X_LPARAM(l_param); 
		//	y_pos = GET_Y_LPARAM(l_param);
			GetCursorPos(&p);
			ScreenToClient(hwnd, &p);
			global_events.mouse_pos.x = p.x;
			global_events.mouse_pos.y = p.y;
		break;
		case WM_MOUSEWHEEL:
			global_events.mouse_wheel_delta = GET_WHEEL_DELTA_WPARAM(w_param);

		default:
			return DefWindowProc(hwnd, u_msg, w_param, l_param);
			
	}
	return 0;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*NOTE:(Dylan): Window based function implentation*/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void window_initialize_win32(Window_Win32* window, const char* window_name, uint32_t x, uint32_t y, uint32_t w, uint32_t h, bool enable_vsync, HINSTANCE instance)
{
	window->window_name = window_name;
	window->x = x;
	window->y = y;
	window->width = w;
	window->height = h;
	window->enable_vsync = enable_vsync;

	#ifdef DEBUG
		if(AttachConsole(ATTACH_PARENT_PROCESS))
		{
			freopen("CONOUT$", "w", stdout);
			freopen("CONOUT$", "w", stderr);
			freopen("CONIN$", "r", stdin);
			printf("Attached console\n");


		}else if(AllocConsole()){
			freopen("CONOUT$", "w", stdout);
			freopen("CONOUT$", "w", stderr);
			freopen("CONIN$", "r", stdin);
			printf("Allocated new console\n");
			
		}
	#endif


	LPCTSTR CLASS_NAME = "Dyl Engine Window";
	WNDCLASS window_class = {0};
	window_class.style = CS_OWNDC | CS_HREDRAW | CS_VREDRAW;
	window_class.hIcon = LoadIcon(NULL, IDI_WINLOGO);
	window_class.hCursor = LoadCursor(NULL, IDC_ARROW);
	window_class.hbrBackground = NULL;
	window_class.lpfnWndProc = WindowProc;
	window_class.hInstance = instance;
	window_class.lpszClassName = CLASS_NAME;
	if(!RegisterClass(&window_class) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
	{
		fprintf(stderr, "RegisterClass failed: %lu\n", GetLastError());
		exit(EXIT_FAILURE);
	}


	//DUMMY WINDOW
	HWND fake_wnd = CreateWindowEx(0, CLASS_NAME, "Fake Window", WS_CLIPSIBLINGS | WS_CLIPCHILDREN, 0,0,1,1, NULL, NULL, instance, NULL);
	if(!fake_wnd)
	{
		fprintf(stderr, "Temporary OpenGL window creation failed: %lu\n", GetLastError());
		exit(EXIT_FAILURE);
	}
	HDC fake_dc = GetDC(fake_wnd);
	if(!fake_dc) exit(EXIT_FAILURE);
	PIXELFORMATDESCRIPTOR fake_pfd;
	memset(&fake_pfd, 0, sizeof(fake_pfd));
	fake_pfd.nSize = sizeof(fake_pfd);
	fake_pfd.nVersion = 1;
	fake_pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
	fake_pfd.iPixelType = PFD_TYPE_RGBA;
	fake_pfd.cColorBits = 32;
	fake_pfd.cAlphaBits = 8;
	fake_pfd.cDepthBits = 24;
	
	int fake_pf = ChoosePixelFormat(fake_dc, &fake_pfd);
	if(!fake_pf)
	{
		MessageBox(NULL, "ChoosePixelFormat() failed cannot find suitable format.", "Error", MB_OK);
		exit(EXIT_FAILURE);
	}
	int fake_spf = SetPixelFormat(fake_dc, fake_pf, &fake_pfd);
	if(!fake_spf)
	{
		MessageBox(NULL, "SetPixelFormat() failed cannot find suitable format.", "Error", MB_OK);
		exit(EXIT_FAILURE);
	}	
	DescribePixelFormat(fake_dc, fake_pf, sizeof(PIXELFORMATDESCRIPTOR), &fake_pfd);
	
	//DUMMY CTX
	HGLRC fake_rc = wglCreateContext(fake_dc);
	if(!fake_rc)
	{
		MessageBox(NULL, "wglCreateContext() failed", "ERROR", MB_OK);
		exit(EXIT_FAILURE);
	}
	
	if(!wglMakeCurrent(fake_dc, fake_rc))
	{
		MessageBox(NULL, "wglMakeCurrent() failed", "ERROR", MB_OK);
		exit(EXIT_FAILURE);
	}

	if(!gladLoadWGL(fake_dc) || !wglChoosePixelFormatARB || !wglCreateContextAttribsARB)
	{
		MessageBox(NULL, "The graphics driver does not provide the required WGL extensions.", "OpenGL initialization failed", MB_OK);
		exit(EXIT_FAILURE);
	}

	wglMakeCurrent(NULL, NULL);
	wglDeleteContext(fake_rc);
	ReleaseDC(fake_wnd, fake_dc);
	DestroyWindow(fake_wnd);
	DWORD dwStyle = WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME;



	window->window_handle = CreateWindowEx(0, CLASS_NAME,(LPCSTR)window->window_name.c_str(), dwStyle, 
									 window->x, window->y, window->width, window->height, NULL, NULL, instance, NULL);

	if(!window->window_handle)
	{
		fprintf(stderr, "ERROR: Unable to setup window\n");
		exit(0);
	}
	window->is_window_open = true;
	
	window->device_context = GetDC(window->window_handle);
	int pixelAttribs[] = {
	WGL_DRAW_TO_WINDOW_ARB, GL_TRUE,
	WGL_SUPPORT_OPENGL_ARB, GL_TRUE,
	WGL_DOUBLE_BUFFER_ARB, GL_TRUE,
	WGL_PIXEL_TYPE_ARB, WGL_TYPE_RGBA_ARB,
	WGL_ACCELERATION_ARB, WGL_FULL_ACCELERATION_ARB,
	WGL_COLOR_BITS_ARB, 32,
	WGL_ALPHA_BITS_ARB, 8,
	WGL_DEPTH_BITS_ARB, 24,
	WGL_STENCIL_BITS_ARB, 8,
	WGL_SAMPLE_BUFFERS_ARB, GL_TRUE,
	WGL_SAMPLES_ARB, 4,
	0
	};
	int pfid = 0;
	UINT num_formats = 0;
	bool status = wglChoosePixelFormatARB(window->device_context, pixelAttribs, NULL, 1, &pfid, &num_formats);
	if(!status || !num_formats)
	{
		// Multisampling is optional; retry without the sample attributes.
		pixelAttribs[18] = 0;
		status = wglChoosePixelFormatARB(window->device_context, pixelAttribs, NULL, 1, &pfid, &num_formats);
	}
	if(!status || !num_formats)
	{
		MessageBox(NULL, "wglChoosePixelFormatARB() failed.", "ERROR", MB_OK);
		exit(EXIT_FAILURE);
	}


	PIXELFORMATDESCRIPTOR pfd;
	memset(&pfd, 0, sizeof(pfd));
	pfd.nSize = sizeof(pfd);
	pfd.nVersion = 1;
	pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL;
	pfd.iPixelType = PFD_TYPE_RGBA;
	pfd.cColorBits = 16;
	DescribePixelFormat(window->device_context, pfid, sizeof(PIXELFORMATDESCRIPTOR), &pfd);
	int spf = SetPixelFormat(window->device_context, pfid, &pfd);
	if(!spf)
	{
		MessageBox(NULL, "SetPixelFormat() failed cannot find suitable format.", "Error", MB_OK);
		exit(EXIT_FAILURE);
	}	


	const int major_min = 3, minor_min = 0;
	const int contextAttribs[] = {
	WGL_CONTEXT_MAJOR_VERSION_ARB, major_min,
	WGL_CONTEXT_MINOR_VERSION_ARB, minor_min,
	WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_ES2_PROFILE_BIT_EXT, 
	0
	};

	window->gl_context = wglCreateContextAttribsARB(window->device_context, 0, contextAttribs);
	if(!window->gl_context)
	{
		MessageBox(NULL, "Unable to setup window gl_context :(.", "ERROR", MB_OK );
		exit(EXIT_FAILURE);
	}
	if(!wglMakeCurrent(window->device_context, window->gl_context) || !gladLoadGL())
	{
		MessageBox(NULL, "Unable to activate and load the OpenGL context.", "OpenGL initialization failed", MB_OK);
		exit(EXIT_FAILURE);
	}
	if(wglSwapIntervalEXT) 
		wglSwapIntervalEXT(window->enable_vsync);

	ShowWindow(window->window_handle, SW_SHOW);
	
	RECT client_rect;
	GetClientRect(window->window_handle, &client_rect);
	window->client_width  = (float)(client_rect.right - client_rect.left);
	window->client_height = (float)(client_rect.bottom - client_rect.top);

	window->delta_time = 0.0f;
	window->frame_count = 0;
	window->fps_timer = 0.0f;
	window->fps = 0.0f;
	QueryPerformanceFrequency(&window->frequency);
	QueryPerformanceCounter(&window->start_time);

	

	
}


uint32_t window_get_current_width(Window_Win32* window)
{

	RECT window_rect;
	GetClientRect(window->window_handle, &window_rect);
	window->client_width  = (float)(window_rect.right - window_rect.left);
	return window->client_width;

}

uint32_t window_get_current_height(Window_Win32* window)
{

	RECT window_rect;
	GetClientRect(window->window_handle, &window_rect);
	window->client_height = (float)(window_rect.bottom - window_rect.top);
	return window->client_height;

}

void window_set_vsync(Window_Win32* window, bool enable_vsync)
{
	window->enable_vsync = enable_vsync;
	if(wglSwapIntervalEXT) wglSwapIntervalEXT(window->enable_vsync);
}
void window_start(Window_Win32* window)
{
	wglMakeCurrent(window->device_context, window->gl_context);
}
void window_end(Window_Win32* window)
{
	
	QueryPerformanceCounter(&window->end_time);
	window->delta_time = ((float)(window->end_time.QuadPart - window->start_time.QuadPart) / window->frequency.QuadPart);
	window->start_time = window->end_time;
	window->frame_count++;
	window->fps_timer += window->delta_time;
	if(window->fps_timer >= 1.0)
	{
		window->fps = window->frame_count;
		window->frame_count = 0;
		window->fps_timer -= 1.0f;
	}
	SwapBuffers(window->device_context);
}
void window_destroy(Window_Win32* window)
{
	
	window->x = 0;
	window->y = 0;
	window->width = 0;
	window->height = 0;
	wglMakeCurrent(NULL, NULL);
	FreeConsole();
	if(window->gl_context)
		wglDeleteContext(window->gl_context);

	if(window->device_context)
		ReleaseDC(window->window_handle, window->device_context);

	if(window->window_handle)
		DestroyWindow(window->window_handle);
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*NOTE:(Dylan): Event based function implentation*/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void event_initialize(Event_Win32* event)
{
	for(int i = 0; i < KEY_AMOUNT; ++i)
	{
		event->keys[i].key_state = KEY_RELEASED;
		event->keys[i].key_type = static_cast<Event_Key_Type>(i);
	}

}

int event_poll(Event_Win32* event)
{
	return PeekMessage(&event->event_handle, NULL, 0, 0, PM_REMOVE);
}

bool event_window_dispatch(Event_Win32* event, Event_State state)
{
	
	bool is_pressed = false;	
	if(event->event_handle.message == event_state_translate(state))
	{
		if(event->event_handle.message == WM_QUIT)
		{
			is_pressed = true;
		}	
	}
	if(global_events.window_resize && state == SYS_RESIZE)
	{
		is_pressed = true;
		global_events.window_resize = false;

	}

	return is_pressed;
}
bool event_key_handle(Event_Win32* event, Event_Key_Type type, Event_State state)
{
	
	bool is_active = false;
	if(event->event_handle.message == event_state_translate(state))
	{
		if(event->event_handle.wParam == event_key_translate(type))	
		{
			event->keys[type].key_state = state;
			is_active = true;
		//	printf("Key press has been initialized\n");
		}

	}

	if(state == MOUSE_KEY_LPRESS)
	{
		is_active = global_events.lmouse_pressed;
	}else if (state == MOUSE_KEY_LRELEASED){

		is_active = global_events.lmouse_released;

	}

	if(state == MOUSE_KEY_RPRESS)
	{
		is_active = global_events.rmouse_pressed;
	}else if (state == MOUSE_KEY_RRELEASED){
		is_active = global_events.rmouse_released;

	}

	event->keys[type].is_active = is_active;
	return is_active;
}
int event_state_translate(Event_State state)
{
	switch(state)
	{
		case KEY_PRESSED:
			return WM_KEYDOWN;
		case KEY_RELEASED:
			return WM_KEYUP;
		case MOUSE_KEY_LPRESS:
			return WM_LBUTTONDOWN;
		case MOUSE_KEY_RPRESS:
			return WM_RBUTTONDOWN;
		case MOUSE_KEY_LRELEASED:
			return WM_LBUTTONUP;
		case MOUSE_KEY_RRELEASED:
			return WM_RBUTTONUP;
		case MOUSE_MOVEMENT:
			return WM_MOUSEMOVE;
		case SYS_QUIT:
			return WM_QUIT;
		case SYS_RESIZE:
			return WM_SIZE;
	}
	
}



int event_key_translate(Event_Key_Type key)
{
	switch(key)
	{
		case KEY_A:
			return 0x41;
		break;
		case KEY_B:
			return 0x42;
		break;
		case KEY_C:
			return 0x43;
		break;
		case KEY_D:
			return 0x44;
		break;
		case KEY_E:
			return 0x45;
		break;
		case KEY_F:
			return 0x46;
		break;
		case KEY_G:
			return 0x47;
		break;
		case KEY_H:
			return 0x48;
		break;
		case KEY_I:
			return 0x49;
		break;
		case KEY_J:
			return 0x4A;
		break;
		case KEY_K:
			return 0x4B;
		break;
		case KEY_L:
			return 0x4C;
		break;
		case KEY_M:
			return 0x4D;
		break;
		case KEY_N:
			return 0x4E;
		break;
		case KEY_O:
			return 0x4F;
		break;
		case KEY_P:
			return 0x50;
		break;
		case KEY_Q:
			return 0x51;
		break;
		case KEY_R:
			return 0x52;
		break;
		case KEY_S:
			return 0x53;
		break;
		case KEY_T:
			return 0x54;
		break;
		case KEY_U:
			return 0x55;
		break;
		case KEY_V:
			return 0x56;
		break;
		case KEY_W:
			return 0x57;
		break;
		case KEY_X:
			return 0x58;
		break;
		case KEY_Y:
			return 0x59;
		break;
		case KEY_Z:
			return 0x5A;
		break;
		case KEY_SPACE:
			return 0x20;
		break;
		case KEY_TAB:
			return 0x09;
		break;
		case KEY_LSHIFT:
			return 0x10;
		break;
		case MOUSE_KEY_LBUTTON:
			return VK_LBUTTON;
		break;
		case MOUSE_KEY_RBUTTON:
			return VK_RBUTTON;
		break;
		case MOUSE_KEY_MBUTTON:
			return VK_MBUTTON;
		break;

	}
}
void event_mouse_movement(Event_Win32* event)
{
	event->mouse_pos_x = global_events.mouse_pos.x;
	event->mouse_pos_y = global_events.mouse_pos.y;

//ui_manager.events.mouse_pos.x = (float)p.x;
//ui_manager.events.mouse_pos.y = (float)p.y;
}


int event_get_mouse_wheel_delta(Event_Win32* event)
{
	event->mouse_wheel_delta = global_events.mouse_wheel_delta;
	return event->mouse_wheel_delta;
}
void event_end(Event_Win32* event)
{
	TranslateMessage(&event->event_handle);
	DispatchMessage(&event->event_handle);
}



bool platform_win32_have_received_connection(Platform_Win32* platform)
{
	
/*	NLM_CONNECTIVITY connection_status;
	if(GetConnectivity(&connection_status) != S_OK)
	{
		platform->is_connected = false;
		fprintf(stderr, "Connection is strange\n");
	}else{
		if(connection_status != NLM_CONNECTIVITY_DISCONNECTED)
		{
			platform->is_connected = true;
		}
	}*/
    DWORD connection_flags;
	if(InternetGetConnectedState(&connection_flags, 0))
	{

		platform->is_connected = !(connection_flags & INTERNET_CONNECTION_OFFLINE) ? true : false;

	}else{
		platform->is_connected = false;
	}
	return platform->is_connected;
}

inline size_t write_callback(char* ptr, size_t size, size_t count, void* userdata) noexcept {
  try {
    auto& output = *static_cast<std::string*>(userdata);
    const auto bytes = size * count;
    if (bytes > 16 * 1024 * 1024 - output.size()) return 0;
    output.append(ptr, bytes);
    return bytes;
  } catch (...) { return 0; }
}



/*static size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) 
{
    size_t total_size = size * nmemb;
    strncat((char *)userp, (char *)contents, total_size);
    return total_size;
}*/




Network_Request_Status make_network_request(String8* url, std::string* response)
{
	Network_Request_Status request_status = NETWORK_NIL;
	CURL* curl = curl_easy_init();
	curl_easy_setopt(curl, CURLOPT_URL, url->string_data);
	curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
	curl_easy_setopt(curl, CURLOPT_WRITEDATA, response);
	curl_easy_setopt(curl, CURLOPT_PROTOCOLS_STR, "https");
	curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10L);
	curl_easy_setopt(curl, CURLOPT_TIMEOUT, 30L);
	curl_easy_setopt(curl, CURLOPT_USERAGENT, "HudsonRiverTideSimulation/1.0");
	CURLcode result = curl_easy_perform(curl);


	

	//ASSERT(result == CURLE_OK, "NOAA request failed: %s", curl_easy_strerror(result));


	if(result != CURLE_OK)
	{
		request_status = NETWORK_BAD;
		fprintf(stderr,"NOAA request failed: %s", curl_easy_strerror(result));
		return request_status;
	}else{
		request_status = NETWORK_OK;
	}

	long status = 0;
	if (curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status) != CURLE_OK || status != 200)
	{
		request_status = NETWORK_BAD;
		fprintf(stderr, "NOAA returned HTTP %d", status);
		
	}

	return request_status;
}






Language_ID_Type platform_win32_get_language()
{
	
	wchar_t str[LOCALE_NAME_MAX_LENGTH];
	//NOTE: (Dylan) This gives a iso 639-1 code that is stored in str, it is formatted as [LANGUAGE]-[REGION], language is stored as two 
	//letters, if it doesnt have a two letter code it will fall back to iso 639-2/T which is a 3 letter code
	u64 buffer_size = GetUserDefaultLocaleName(str, LOCALE_NAME_MAX_LENGTH);


	Temp_Arena scratch = temp_arena_scratch_get(NULL, 0, 4097);
	String8 language_local_code = string8_lit_fmt(scratch.arena, "%ls", str);
	String8* language_code_buffer = string8_split(scratch.arena, language_local_code.string_data, '-');
	printf("Language_id: %s\n", language_code_buffer[0].string_data);
	Language_ID_Type language_id = LANGUAGE_ID_NONE;	
	if(strcmp((char*)language_code_buffer[0].string_data, LANGUAGE_TEXT_ID_ENGLISH) == 0)
	{
		language_id = LANGUAGE_ID_ENGISH;
	}else if(strcmp((char*)language_code_buffer[0].string_data, LANGUAGE_TEXT_ID_SPANISH) == 0)
	{
		language_id = LANGUAGE_ID_SPANISH;
	}
	
	temp_arena_scratch_end(scratch);
	return language_id;
}



String16 platform_win32_get_time(Arena* arena)
{
	SYSTEMTIME lt;
    GetLocalTime(&lt);
	
	String16 time = string16_lit_fmt(arena, "%d-%d-%d %d:%d", lt.wYear, lt.wMonth,lt.wDay, lt.wHour, lt.wMinute);
	return time;
}


float platform_win32_get_delta_time(Platform_Win32* platform)
{
	return platform->platform_window.delta_time;
}
float platform_win32_get_fps(Platform_Win32* platform)
{
	return platform->platform_window.fps;
}


