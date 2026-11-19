#include "language_table.hpp"
#include "platform/platform.h"
#include "platform/platform_language.h"
#include "utils.h"
#include "config.h"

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

	text_manager_push(manager, STR16_LIT("Work in progress"
							" V"
							VERSION), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_VERSION_NOTE);
	text_manager_push(manager, STR16_LIT("¡En proceso!"
		" V"
		VERSION), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_VERSION_NOTE);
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
	text_manager_push(manager, STR16_LIT("Visión correcta"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_RIGHT_VIEW_CONTAINER);


	text_manager_push(manager, STR16_LIT("Play"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_PLAY);
	text_manager_push(manager, STR16_LIT("Jugar"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_PLAY);


	text_manager_push(manager, STR16_LIT("Stop"), LANGUAGE_TEXT_ENGLISH, TEXT_CATEGORY_STOP);
	text_manager_push(manager, STR16_LIT("Detener"), LANGUAGE_TEXT_SPANISH, TEXT_CATEGORY_STOP);






















	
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


void text_manager_clear(Language_Text_Manager* manager)
{
	manager->text_count = 0;
}
