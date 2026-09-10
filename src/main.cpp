/*#include "SDL_video.h"
#include <gl/gl.h>
#include <SDL2/SDL.h>*/


#include <cstdlib>
#include <iostream>
#define SDL_MAIN_HANDLED
#include <SDL2/SDL.h>
//#include <SDL2/SDL_opengl.h>


#ifdef __EMSCRIPTEN__
	#include <emscripten.h>
	#include <SDL2/SDL_opengl.h>
#else
//	#include <SDL2/SDL_opengl.h>
	#include <glad/glad.h>
	#include "glad.c"
#endif


#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
SDL_Event event;
bool is_running = true;

SDL_GLContext gl_ctx;
SDL_Window* window;


void application_loop()
{
	while(SDL_PollEvent(&event) != 0)
	{
		if(event.type == SDL_QUIT)
		{
			is_running = false;
		}
	}
	#ifndef __EMSCRIPTEN__
		SDL_GL_MakeCurrent(window, gl_ctx);
	#endif
	glClearColor(1.0,0,0,1.0);
	glClear(GL_COLOR_BUFFER_BIT);
	SDL_GL_SwapWindow(window);
		
	
}

int main(int argc, char* argv[])
{
	if(SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		fprintf(stderr, "Unable to initialize SDL: %s", SDL_GetError());
		return -1;
	}


	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);

    window = SDL_CreateWindow("Hudson River Tide Simulation", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN | SDL_WINDOW_OPENGL);


	gl_ctx = SDL_GL_CreateContext(window);
	SDL_GL_SetSwapInterval(1);

	#ifdef __EMSCRIPTEN__
		emscripten_set_main_loop(application_loop, 0, 1);
	#else
	if(!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
	{
		fprintf(stderr,"unable to initialize Opengl\n");
		return 0;

	}


	while(is_running)
	{
		application_loop();
		SDL_Delay(16);
	}
	#endif




	SDL_DestroyWindow(window);
	SDL_Quit();

		

	return 0;
}



