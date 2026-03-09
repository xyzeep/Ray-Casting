#include <SDL3/SDL.h>
#include <stdio.h>
#include <math.h>

#define RED 0xffff0000
#define WHITE 0xffffffff
#define BLACK 0x00000000
#define GREEN 0xff00ff00
#define PLAYER_COLOR 0xff00ff00
#define WIDTH 1200
#define HEIGHT 800

#define MAP_ROWS 5
#define MAP_COLS 5
#define CELL_SIZE 50

#define DEG2RAD M_PI/180.0

#define CELL_WIDTH (WIDTH/MAP_ROWS)
#define CELL_HEIGHT (HEIGHT/MAP_COLS)
#define SCENE_WIDTH (MAP_COLS*CELL_SIZE)
#define SCENE_HEIGHT (MAP_ROWS*CELL_SIZE)

#define RAY_STEP 10
#define POV 80


int map[MAP_ROWS][MAP_COLS] = {
    {0, 0, 0, 1, 0},
    {0, 0, 1, 1, 0},
    {1, 0, 0, 1, 1},
    {1, 0, 0, 0, 1},
    {1, 1, 1, 0, 1},
};


typedef struct {
    float x, y, angle;
} Player;



void DrawScene(SDL_Surface* surface){
    for(int i = 0; i < MAP_COLS; i++) {
        for(int j = 0; j < MAP_ROWS; j++){
            SDL_Rect cell = {i * CELL_SIZE + 5, j * CELL_SIZE + 5, CELL_SIZE - 5, CELL_SIZE - 5};
            if (map[j][i] == 1) {
                SDL_FillSurfaceRect(surface, &cell, RED);
            }
            else {
                SDL_FillSurfaceRect(surface, &cell, WHITE);
            }
        }
    }
}

void DrawPlayer(SDL_Surface* surface, Player player) {
    SDL_Rect player_rect = {player.x, player.y, 30, 30};
    SDL_FillSurfaceRect(surface, &player_rect, PLAYER_COLOR);
}


double GetWallDistance(Player player, double angle, SDL_Surface* surface) {
    
    angle *= DEG2RAD;
    // starting coors of ray
    double ray_x = player.x;
    double ray_y = player.y;
    
    bool wall_detected = false;
    int cell_x, cell_y;
    while(!wall_detected) {
        
        // if eay goes beyond our scene
        if (ray_x > SCENE_WIDTH || ray_y > SCENE_HEIGHT){
            return -1;
        }
        printf("ray_x and ray_y: %f, %f\n", ray_x, ray_y);

        // ##########################################
        // check which cell is the ray in right now
        cell_x = ray_x / CELL_SIZE;
        cell_y = ray_y / CELL_SIZE;
        // ##########################################

        printf("CellX and CellY: %i, %i\n", cell_x, cell_y);

        if (map[cell_y][cell_x] == 1) {
            wall_detected = true;
            return sqrt(pow(ray_x - player.x, 2) + pow(ray_y - player.y, 2));
        }
        else {
            ray_x += cos(angle) * RAY_STEP; 
            ray_y += sin(angle) * RAY_STEP;
        }

        SDL_Rect ray_point = {ray_x, ray_y, 5, 5};
        SDL_FillSurfaceRect(surface, &ray_point, GREEN);

    }

    printf("################");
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
        
        printf("SCENE: %ix%i\n", SCENE_WIDTH, SCENE_HEIGHT);

        DrawScene(surface);
        // DrawPlayer(surface, player);
        double distance = GetWallDistance(player, player.angle, surface);
        printf("DISTANCE: %f\n", distance);

        SDL_UpdateWindowSurface(window);
        SDL_Delay(100);
    }

    return 0;
}

