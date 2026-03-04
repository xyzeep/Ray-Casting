#include <SDL3/SDL.h>
#include <stdio.h>
#include <math.h>


#define WIDTH 1200
#define HEIGHT 800
int main() {

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Ray Casting", WIDTH, HEIGHT, 0);
    

    int running = 1;
    while (running) {

    }

    return 0;
}

