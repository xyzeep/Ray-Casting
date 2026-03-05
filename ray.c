#include <SDL3/SDL.h>
#include <stdio.h>
#include <math.h>

#define WHITE 0xffffffff
#define BLACK 0x00000000

#define WIDTH 1200
#define HEIGHT 800

#define POV 80

int map[5][5] = {
    {0, 0, 0, 1, 0},
    {0, 1, 1, 1, 1},
    {0, 0, 0, 1, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 0, 1, 0},
};


typedef struct {
    float x, y, angle;
} Player;


Player player = {0, 0, 45};

int main() {

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Ray Casting", WIDTH, HEIGHT, 0);
    SDL_Surface *surface = SDL_GetWindowSurface(window);


    int running = 1;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type){
                case SDL_EVENT_QUIT:
                    running = 0;
                    break;
            }
        }


        SDL_Rect rect = {0, 0, WIDTH, HEIGHT};
        SDL_FillSurfaceRect(surface, &rect, WHITE);

        SDL_UpdateWindowSurface(window);

        SDL_Delay(100);
    }

    return 0;
}

