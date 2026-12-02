#pragma once
#include <cstdint>


enum Network_Request_Status
{
	NETWORK_NIL = 0,
	NETWORK_OK,
	NETWORK_BAD,
};

enum Event_Key_Type
{
	KEY_NONE = 0,
	KEY_A,
	KEY_B,
	KEY_C,
	KEY_D,
	KEY_E,
	KEY_F,
	KEY_G,
	KEY_H,
	KEY_I,
	KEY_J,
	KEY_K,
	KEY_L,
	KEY_M,
	KEY_N,
	KEY_O,
	KEY_P,
	KEY_Q,
	KEY_R,
	KEY_S,
	KEY_T,
	KEY_U,
	KEY_V,
	KEY_W,
	KEY_X,
	KEY_Y,
	KEY_Z,
	KEY_SPACE,
	KEY_TAB,
	KEY_LSHIFT,
	KEY_LCTRL,
	MOUSE_KEY_LBUTTON,
	MOUSE_KEY_RBUTTON,
	MOUSE_KEY_MBUTTON,
	KEY_AMOUNT,

	

};

enum Event_State : uint16_t
{
	KEY_PRESSED,
	KEY_RELEASED,
	MOUSE_KEY_LPRESS,
	MOUSE_KEY_RPRESS,
	MOUSE_KEY_LRELEASED,
	MOUSE_KEY_RRELEASED,
	MOUSE_MOVEMENT,
	SYS_QUIT,
	SYS_RESIZE,

};

struct Event_Key
{
	Event_Key_Type key_type;
	Event_State key_state;
	bool is_active;
};



