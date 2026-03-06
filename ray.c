#include <SDL3/SDL.h>
#include <stdio.h>
#include <math.h>

#define WHITE 0xffffffff
#define BLACK 0x00000000
#define PLAYER_COLOR 0xff00ff00
#define WIDTH 1200
#define HEIGHT 800
#define MAP_ROWS 5
#define MAP_COLS 5

#define CELL_WIDTH (WIDTH/MAP_ROWS)
#define CELL_HEIGHT (HEIGHT/MAP_COLS)

#define POV 80

int map[MAP_ROWS][MAP_COLS] = {
    {0, 0, 0, 1, 0},
    {0, 1, 1, 1, 1},
    {0, 0, 0, 1, 0},
    {0, 1, 0, 1, 0},
    {0, 0, 0, 1, 0},
};


typedef struct {
    float x, y, angle;
} Player;


void DrawPlayer(SDL_Surface* surface, Player player) {
    SDL_Rect player_rect = {player.x, player.y, 30, 30};
    SDL_FillSurfaceRect(surface, &player_rect, PLAYER_COLOR);
}


Player player, map
double GetWallDistance(map){
    bool wall_detected = false;
    
    double ray_x = player.x;
    double ray_y = player.y;

    // boundary checking
    if () {
    }

}

    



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
        SDL_FillSurfaceRect(surface, &rect, BLACK);
        

        if (detectCollision()) {
            printf("WALL DETECTED");
        }
        DrawPlayer(surface, player);

        SDL_UpdateWindowSurface(window);

        SDL_Delay(100);
    }

    return 0;
}

