#include "language_table.hpp"
#include "platform/platform.h"
#include "platform/platform_language.h"
#include "utils.h"
#include "config.h"
#include <cstdio>

void text_manager_initialize(Language_Text_Manager* manager)
{
	memset(manager->text_manager, 0, sizeof(manager->text_manager));
	memset(manager->text_manager_cache, 0, sizeof(manager->text_manager));

	manager->text_count = 0;

	//Get platforms current default langauge
	//Find the default o.s language( only supporting english and spanish )
	Language_ID_Type language_id = platform_get_language();
	if(language_id == LANGUAGE_ID_ENGISH)
	{
		manager->default_language = LANGUAGE_TEXT_ENGLISH;
	}else if(language_id == LANGUAGE_ID_SPANISH){
		manager->default_language = LANGUAGE_TEXT_SPANISH;
	}else{
		manager->default_language = LANGUAGE_TEXT_ENGLISH;
	}
	
	//Set the current language to the default language at first
	
	manager->current_language = manager->default_language;
	#ifdef DEBUG

	text_manager_push(manager, STR16_LIT("Work in progress"
							" V"
							VERSION), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_VERSION_NOTE);
	text_manager_push(manager, STR16_LIT("¡En proceso!"
		" V"
		VERSION), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_VERSION_NOTE);
	#else
	text_manager_push(manager, STR16_LIT("V"
							VERSION), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_VERSION_NOTE);
	text_manager_push(manager, STR16_LIT("V"
		VERSION), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_VERSION_NOTE);
	#endif
	text_manager_push(manager, STR16_LIT("Current timestamp"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_TIMESTAMP_SLIDER);
	text_manager_push(manager, STR16_LIT("Marca de tiempo actual"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_TIMESTAMP_SLIDER);
	text_manager_push(manager, STR16_LIT("Location (Left)"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_LOCATION_LEFT);
	text_manager_push(manager, STR16_LIT("Ubicación (Izquierda)"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_LOCATION_LEFT);
	text_manager_push(manager, STR16_LIT("Location (Right)"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_LOCATION_RIGHT);
	text_manager_push(manager, STR16_LIT("Ubicación (Derecha)"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_LOCATION_RIGHT);
	text_manager_push(manager, STR16_LIT("Water level"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_WATER_LEVEL);
	text_manager_push(manager, STR16_LIT("Nivel de agua"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_WATER_LEVEL);

	text_manager_push(manager, STR16_LIT("English"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_SELECTED_LANGUAGE_LEFT);
//	text_manager_push(manager, STR16_LIT("inglés"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_SELECTED_LANGUAGE_LEFT);

	text_manager_push(manager, STR16_LIT("Espanol"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_SELECTED_LANGUAGE_RIGHT);
//	text_manager_push(manager, STR16_LIT("Spanish"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_SELECTED_LANGUAGE_RIGHT);


	text_manager_push(manager, STR16_LIT("Time Travel"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_TIME_TRAVEL_PANEL);
	text_manager_push(manager, STR16_LIT("Viajes en el tiempo"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_TIME_TRAVEL_PANEL);


	text_manager_push(manager, STR16_LIT("Places"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_PLACES_PANEL);
	text_manager_push(manager, STR16_LIT("Lugares"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_PLACES_PANEL);

	text_manager_push(manager, STR16_LIT("Tidal Data"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_TIDAL_DATA_PANEL);
	text_manager_push(manager, STR16_LIT("Datos de mareas"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_TIDAL_DATA_PANEL);

	text_manager_push(manager, STR16_LIT("Change"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_CHANGE);
	text_manager_push(manager, STR16_LIT("Cambiar"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_CHANGE);


	text_manager_push(manager, STR16_LIT("Left View"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_LEFT_VIEW_CONTAINER);
	text_manager_push(manager, STR16_LIT("Vista izquierda"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_LEFT_VIEW_CONTAINER);


	text_manager_push(manager, STR16_LIT("Right View"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_RIGHT_VIEW_CONTAINER);
	text_manager_push(manager, STR16_LIT("Vista derecha"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_RIGHT_VIEW_CONTAINER);


	text_manager_push(manager, STR16_LIT("Play"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_PLAY);
	text_manager_push(manager, STR16_LIT("Jugar"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_PLAY);


	text_manager_push(manager, STR16_LIT("Stop"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_STOP);
	text_manager_push(manager, STR16_LIT("Detener"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_STOP);


	text_manager_push(manager, STR16_LIT("Speed"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_SPEED);
	text_manager_push(manager, STR16_LIT("Acelerar"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_SPEED);


	text_manager_push(manager, STR16_LIT("Fast"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_FAST);
	text_manager_push(manager, STR16_LIT("Rapido"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_FAST);

	text_manager_push(manager, STR16_LIT("Slow"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_SLOW);
	text_manager_push(manager, STR16_LIT("lento"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_SLOW);


	text_manager_push(manager, STR16_LIT("Controls:"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_CONTROL);
	text_manager_push(manager, STR16_LIT("Controls:"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_CONTROL);


	text_manager_push(manager, STR16_LIT("W/S - Zoom in, Zoom out"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_W_S);
	text_manager_push(manager, STR16_LIT("W/S - Dar un golpe de zoom, Alejar"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_W_S);


	text_manager_push(manager, STR16_LIT("A/D - Rotate left, Rotate right"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_A_D);
	text_manager_push(manager, STR16_LIT("A/D - Girar a la izquierda, Girar a la derecha"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_A_D);

	text_manager_push(manager, STR16_LIT("Q/E - Tilt up, Tilt down"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_Q_E);

	text_manager_push(manager, STR16_LIT("Q/E - Movimiento de cámara hacia arriba, Inclinar hacia abajo"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_Q_E);
	text_manager_push(manager, STR16_LIT("F/G - 3D Left, Right toggle"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_F_G);
	text_manager_push(manager, STR16_LIT("F/G - Conmutador 3D izquierda/derecha"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_F_G);



	text_manager_push(manager, STR16_LIT("High Tide:"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_HIGH_TIDE);
	text_manager_push(manager, STR16_LIT("Marea Alta:"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_HIGH_TIDE);

	text_manager_push(manager, STR16_LIT("Low tide:"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_LOW_TIDE);
	text_manager_push(manager, STR16_LIT("Marea baja:"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_LOW_TIDE);

	text_manager_push(manager, STR16_LIT("Tidal Height:"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_TIDAL_HEIGHT);
	text_manager_push(manager, STR16_LIT("Altura de marea:"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_TIDAL_HEIGHT);








	
}

void text_manager_change_language(Language_Text_Manager* manager, Language_Text_Types language)
{
	if(language == manager->current_language)
		return;
	
	manager->current_language = language;
}

void text_manager_push(Language_Text_Manager* manager, String16 text, Language_Text_Types language, Text_Category category)
{
	if(manager->text_count >= TEXT_TABLE_COUNT)
		return;

	manager->text_manager[manager->text_count].text = text;
	manager->text_manager[manager->text_count].language = language;
	manager->text_manager[manager->text_count].category = category;
	manager->text_count++;

}
String16 text_manager_get_text(Language_Text_Manager* manager, Text_Category category)
{
	String16 str;
	for(u64 idx = 0; idx < manager->text_count; ++idx)
	{
		if(manager->text_manager[idx].language == manager->current_language)
		{
			if(manager->text_manager[idx].category == category)
			{
				str = manager->text_manager[idx].text;
				break;
			}
		}
	}
	return str;
}

const char* text_format_timestamp(Language_Text_Manager* manager, const char* timestamp, char* out, u64 out_size)
{
	if(!out || out_size == 0)
		return out;

	out[0] = '\0';

	int year = 0, month = 0, day = 0, hour = 0, minute = 0;
	if(!timestamp || sscanf(timestamp, "%d-%d-%d %d:%d", &year, &month, &day, &hour, &minute) != 5
	|| month < 1 || month > 12)
	{
		// Not in the expected format: show it as-is rather than nothing
		snprintf(out, out_size, "%s", timestamp ? timestamp : "");
		return out;
	}

	// Day of the week (0 = Sunday), Sakamoto's method
	static const int month_offsets[12] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
	int y = month < 3 ? year - 1 : year;
	int weekday = (y + y / 4 - y / 100 + y / 400 + month_offsets[month - 1] + day) % 7;

	int hour12 = hour % 12 == 0 ? 12 : hour % 12;
	bool is_pm = hour >= 12;

	if(manager->current_language == LANGUAGE_TEXT_SPANISH)
	{
		static const char* days[7]   = {"domingo", "lunes", "martes", "mi\xC3\xA9rcoles", "jueves", "viernes", "s\xC3\xA1" "bado"};
		static const char* months[12] = {"ene", "feb", "mar", "abr", "may", "jun", "jul", "ago", "sep", "oct", "nov", "dic"};
		snprintf(out, out_size, "%s, %d %s \xC2\xB7 %d:%02d %s",
				 days[weekday], day, months[month - 1], hour12, minute, is_pm ? "p. m." : "a. m.");
	}else
	{
		static const char* days[7]   = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
		static const char* months[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
		snprintf(out, out_size, "%s, %s %d \xC2\xB7 %d:%02d %s",
				 days[weekday], months[month - 1], day, hour12, minute, is_pm ? "PM" : "AM");
	}
	return out;
}




String16 text_format_timestamp(Language_Text_Manager* manager, Arena* arena, const char* timestamp)
{
	s32 year = 0;
	s32 month = 0;
	s32 day = 0;
	s32 hour = 0;
	s32 minute = 0;
	

	String16 timestamp_format{};
	if(!timestamp || sscanf(timestamp, "%d-%d-%d %d:%d", &year, &month, &day,
						 &hour, &minute) != 5 || month < 1 || month > 12)
	{
		timestamp_format = string16_lit_fmt(arena, (char*)"%s", timestamp ? timestamp : "");
		return timestamp_format;
	}


	static const s32 month_offsets[12] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
	s32 y = month < 3 ? year - 1 : year;
	s32 weekday = (y + y / 4 - y / 100 + y / 400 + month_offsets[month - 1] + day) % 7;

	s32 hour12 = hour % 12 == 0 ? 12 : hour % 12;
	bool is_pm = hour >= 12;
	if(manager->current_language == LANGUAGE_TEXT_SPANISH)
	{
		static const char* days[7]   = {"domingo", "lunes", "martes", "mi\xC3\xA9rcoles", "jueves", "viernes", "s\xC3\xA1 bado"};
		static const char* months[12] = {"ene", "feb", "mar", "abr", "may", "jun", "jul", "ago", "sep", "oct", "nov", "dic"};
		
		timestamp_format = string16_lit_fmt(arena, (char*)"%s, %d %s \xC2\xB7 %d:%02d %s", days[weekday], day, months[month - 1], hour12, minute, is_pm ? "p.m." : "a.m.");
	}else
	{
		static const char* days[7]   = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
		static const char* months[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

		timestamp_format = string16_lit_fmt(arena, (char*)"%s, %s %d \xC2\xB7 %d:%02d%s", days[weekday], months[month - 1], day, hour12, minute, is_pm ? "PM" : "AM");

		//timestamp_format = string16_lit_fmt(arena, (char*)"%s", days[weekday]);
	}
	return timestamp_format;
}





String16 text_format_clock(Language_Text_Manager* manager, Arena* arena, const char* timestamp)
{
	s32 year = 0;
	s32 month = 0;
	s32 day = 0;
	s32 hour = 0;
	s32 minute = 0;

	String16 clock_str{};

	if(!timestamp || sscanf(timestamp, "%d-%d-%d %d:%d", &year, &month, &day,
						 &hour, &minute) != 5)
		return clock_str;


	int hour12 = hour % 12 == 0 ? 12 : hour % 12;
	bool is_pm = hour >= 12;

	if(manager->current_language == LANGUAGE_TEXT_SPANISH)
	{
		clock_str = string16_lit_fmt(arena, (char*)"%d:%02d%s", hour12, minute, is_pm ? "p.m." : "a.m.");
	}else{

		clock_str = string16_lit_fmt(arena, (char*)"%d:%02d%s", hour12, minute, is_pm ? "PM" : "AM");
	}

	return clock_str;



}
void text_manager_clear(Language_Text_Manager* manager)
{
	manager->text_count = 0;
}
