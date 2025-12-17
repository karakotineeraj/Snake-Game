#include "SDL3/SDL_scancode.h"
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

enum Direction { UP, DOWN, LEFT, RIGHT };

struct Snake {
	std::deque<SDL_FRect> rectCordinates;
	Direction direction = RIGHT;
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
			} else if (event.type == SDL_EVENT_KEY_DOWN) {
				if(event.key.scancode == SDL_SCANCODE_UP) {
					snakeRect.direction = UP;
				} else if(event.key.scancode == SDL_SCANCODE_DOWN) {
					snakeRect.direction = DOWN;
				} else if(event.key.scancode == SDL_SCANCODE_LEFT) {
					snakeRect.direction = LEFT;
				} else if(event.key.scancode == SDL_SCANCODE_RIGHT) {
					snakeRect.direction = RIGHT;
				}
			}
		}

		SDL_SetRenderDrawColor(render, 0, 0, 0, 255);
		SDL_RenderClear(render);

		SDL_SetRenderDrawColor(render, 0, 255, 0, 255);
		for(auto &i: snakeRect.rectCordinates) {
			if(snakeRect.direction == UP) {
				i.y -= PIXEL_SIZE;
			} else if(snakeRect.direction == DOWN) {
				i.y += PIXEL_SIZE;
			} else if(snakeRect.direction == LEFT) {
				i.x -= PIXEL_SIZE;
			} else if(snakeRect.direction == RIGHT) {
				i.x += PIXEL_SIZE;
			}

			SDL_RenderFillRect(render, &i);

		}
		SDL_RenderPresent(render);
		SDL_Delay(200);
	}
	
	SDL_DestroyRenderer(render);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}
