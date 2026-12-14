#pragma once


#include "utils.h"
enum Language_Text_Types
{
	LANGUAGE_TEXT_ENGLISH = 0,
	LANGUAGE_TEXT_SPANISH,
	LANGUAGE_TEXT_AMOUNT,
};



enum Text_Category
{
	TEXT_CATEGORY_NIL = 0,
	TEXT_CATEGORY_TIME_TRAVEL_PANEL,
	TEXT_CATEGORY_PLACES_PANEL,
	TEXT_CATEGORY_TIDAL_DATA_PANEL,
	TEXT_CATEGORY_CHANGE,
	TEXT_CATEGORY_LEFT_VIEW_CONTAINER,
	TEXT_CATEGORY_RIGHT_VIEW_CONTAINER,
	TEXT_CATEGORY_PLAY,
	TEXT_CATEGORY_STOP,
	TEXT_CATEGORY_TIMESTAMP_SLIDER,
	TEXT_CATEGORY_LOCATION_LEFT,
	TEXT_CATEGORY_LOCATION_RIGHT,
	TEXT_CATEGORY_WATER_LEVEL, 
	TEXT_CATEGORY_VERSION_NOTE,
	TEXT_CATEGORY_SELECTED_LANGUAGE_LEFT,
	TEXT_CATEGORY_SELECTED_LANGUAGE_RIGHT,
	TEXT_CATEGORY_SPEED,
	TEXT_CATEGORY_FAST,
	TEXT_CATEGORY_SLOW,
	TEXT_CATEGORY_CONTROL,
	TEXT_CATEGORY_W_S,
	TEXT_CATEGORY_A_D,
	TEXT_CATEGORY_Q_E,
	TEXT_CATEGORY_F_G,
	TEXT_CATEGORY_HIGH_TIDE,
	TEXT_CATEGORY_LOW_TIDE,
	TEXT_CATEGORY_TIDAL_HEIGHT,
	TEXT_CATEGORY_AMOUNT = TEXT_CATEGORY_TIDAL_HEIGHT,
};


#define TEXT_TABLE_COUNT (TEXT_CATEGORY_AMOUNT * LANGUAGE_TEXT_AMOUNT)
struct Language_Text
{
	String16 text;	
	Text_Category category;
	Language_Text_Types language;

};


struct Language_Text_Manager
{
	Language_Text text_manager[TEXT_TABLE_COUNT];
	Language_Text text_manager_cache[TEXT_TABLE_COUNT];
	u64 text_count;
	Language_Text_Types default_language;
	Language_Text_Types current_language;
};


void text_manager_initialize(Language_Text_Manager* manager);
void text_manager_change_language(Language_Text_Manager* manager, Language_Text_Types language);
void text_manager_push(Language_Text_Manager* manager, String16 text, Language_Text_Types language, Text_Category category);
String16 text_manager_get_text(Language_Text_Manager* manager, Text_Category category);
void text_manager_clear(Language_Text_Manager* manager);
String16 text_format_timestamp(Language_Text_Manager* manager, Arena* arena, const char* timestamp);
String16 text_format_clock(Language_Text_Manager* manager, Arena* arena, const char* timestamp);
