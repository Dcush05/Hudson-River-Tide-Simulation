#include "app.h"
#include "platform/platform.h"
#include "platform/platform_events.h"
#include "platform/platform_win32.h"


App* app;
Application_Loop_Callback_Func_Handle application_loop()
{


	while(platform_event_poll(app->get_platform()))
	{
		if(platform_event_window_dispatch(app->get_platform(), SYS_QUIT))
		{
			app->get_platform()->platform_handle.platform_window.is_window_open = false;
		}


		if(platform_event_key_handle(app->get_platform(), KEY_A, KEY_PRESSED))
		{
			app->r -= 0.05;
			printf("HELLO PRESSING A\n");
		}
		if(platform_event_key_handle(app->get_platform(), KEY_D, KEY_PRESSED))
		{
				
			app->r += 0.05;
			printf("HELLO PRESSING D\n");
		}
		platform_event_end(app->get_platform());
	}
	
	glClearColor(app->r,0,0,1.0);
	glClear(GL_COLOR_BUFFER_BIT);
		
	
}

entry_point
{


	app = new App(application_loop);
	app->run();

	return 0;
}



