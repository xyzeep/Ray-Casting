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
#define CELL_SIZE 50

#define DEG2RAD (M_PI/180)

#define CELL_WIDTH (WIDTH/MAP_ROWS)
#define CELL_HEIGHT (HEIGHT/MAP_COLS)
#define SCENE_WIDTH (MAP_COLS*CELL_SIZE) 
#define SCENE_HEIGHT (MAP_ROWS*CELL_SIZE)

#define RAY_STEP 0.05
#define POV 80


int map[MAP_ROWS][MAP_COLS] = {
    {0, 0, 0, 1, 0},
    {0, 0, 1, 1, 1},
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


double GetWallDistance(Player player, double angle) {

    // starting coors of ray
    double ray_x = player.x;
    double ray_y = player.y;
    
    bool wall_detected = false;
    while(!wall_detected) {
        
        // if eay goes beyond our scene
        if (ray_x > SCENE_WIDTH || ray_y > SCENE_HEIGHT){
            return -1;
        }
        
        int cellx, celly;
        // check which cell is the ray in right now
        if (ray_x == 0){
            cell_x = 
        int cell_x = ray_x/SCENE_WIDTH;
        int cell_y = ray_y/SCENE_HEIGHT;
        printf("CellX and CellY: %i, %i", cell_x, cell_y);
        if (map[cell_x][cell_y] == 1) {
            wall_detected = true;
            return sqrt(pow(ray_x - player.x, 2) + pow(ray_y - player.y, 2));
        }
        ray_x += sin(ray_x) * RAY_STEP; 
        ray_y += cos(ray_y) * RAY_STEP;
    }

    return -1;

}



Player player;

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

        DrawPlayer(surface, player);
        double distance = GetWallDistance(player, player.angle);
        printf("DISTANCE: %f", distance);
        SDL_UpdateWindowSurface(window);
        SDL_Delay(100);
    }

    return 0;
}

