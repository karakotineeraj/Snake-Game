#include <SDL3/SDL_events.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_main.h>
#include <deque>

#define WINDOW_WIDTH 500
#define WINDOW_HEIGHT 500
#define PIXEL_SIZE 10

struct Snake {
	std::deque<SDL_FRect> rectCordinates;
};

int main() {
	SDL_SetAppMetadata("Snake Game", "0.0.1", "test_snake_game");
	bool success = SDL_InitSubSystem(SDL_INIT_EVENTS | SDL_INIT_AUDIO | SDL_INIT_VIDEO);
	if(!success) {
		printf("%s\n", SDL_GetError());
		return -1;
	}

	SDL_Window *window;
	SDL_Renderer *render;

	success = SDL_CreateWindowAndRenderer("Snake Game", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &window, &render);
	if(!success) {
		printf("%s\n", SDL_GetError());
		return -1;
	}

	if(window == NULL || render == NULL) {
		printf("%s\n", SDL_GetError());
		return -1;
	}

	bool quit = false;
	SDL_Event event;

	Snake snakeRect;
	snakeRect.rectCordinates.push_front((SDL_FRect){.x = 50, .y = 50, .w = PIXEL_SIZE, .h = PIXEL_SIZE});

	while(!quit) {
		while(SDL_PollEvent(&event)) {
			if(event.type == SDL_EVENT_QUIT) {
				quit = true;
			}
		}

		SDL_SetRenderDrawColor(render, 0, 0, 0, 255);
		SDL_RenderClear(render);

		SDL_SetRenderDrawColor(render, 0, 255, 0, 255);
		for(auto &i: snakeRect.rectCordinates) {
			SDL_RenderFillRect(render, &i);

		}
		SDL_RenderPresent(render);
	}
	
	SDL_DestroyRenderer(render);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}
