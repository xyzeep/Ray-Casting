#include <SDL3/SDL.h>
#include <stdio.h>
#include <math.h>

#define RED 0xffff0000
#define WHITE 0xffffffff
#define BLACK 0x00000000
#define GRAY 0xff595959
#define GREEN 0xff00ff00
#define BLUE 0xff0000ff
#define YELLOW 0xffffff00
#define PLAYER_COLOR 0xff00ff00
#define RAYS_COLOR 0xffe0fca4

#define WIDTH 1200
#define HEIGHT 800
#define MAP_ROWS 24
#define MAP_COLS 24
#define CELL_WIDTH (WIDTH/MAP_ROWS)
#define CELL_HEIGHT (HEIGHT/MAP_COLS)

#define DEG2RAD M_PI/180.0

#define MOUSE_SENS 1
#define PLAYER_SIZE 1
#define PLAYER_SPEED 1.5
#define RAY_STEP 0.5
#define FOV_STEP 1
#define FOV 98
#define ZOOM_FACTOR 10

#define WALL_WIDTH 10
#define INIT_CELL_SIZE 24

#define MODE_2D 0
#define MODE_3D 1


int g_mode = MODE_3D; // MODE (2D/3D)
int g_cell_size = INIT_CELL_SIZE; // Initial cell size 
const double SCENE_WIDTH = MAP_COLS * INIT_CELL_SIZE;		// map width
const double SCENE_HEIGHT = MAP_ROWS * INIT_CELL_SIZE;	// map height
uint32_t wall_color;


typedef struct {
    float x, y, angle, screen_x, screen_y;
} Player;

int map[MAP_ROWS][MAP_COLS] = {
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,2,2,2,2,2,0,0,0,0,3,0,3,0,3,0,0,0,1},
  {1,0,0,0,0,0,2,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,2,0,0,0,2,0,0,0,0,3,0,0,0,3,0,0,0,1},
  {1,0,0,0,0,0,2,0,0,0,2,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,2,2,0,2,2,0,0,0,0,3,0,3,0,3,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,4,4,4,4,4,4,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,4,0,4,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,4,0,0,0,0,5,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,4,0,4,0,0,0,0,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,4,0,4,4,4,4,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,4,4,4,4,4,4,4,4,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
};

bool check_collision(double x, double y){
    int cell_x = x/g_cell_size;
    int cell_y = y/g_cell_size;
    if (map[cell_y][cell_x] != 0) {
        return true;
    }
    return false;
}


void move_mouse(double x, Player* player) {
    if (x > 0){
        player->angle += MOUSE_SENS;
    } else if (x < 0) {
        player->angle -= MOUSE_SENS;
    }
}


void toggle_mouse(SDL_Window* window, bool* mouse_locked) {
	if (*mouse_locked) {
		SDL_ShowCursor();
		SDL_SetWindowRelativeMouseMode(window, false);
		SDL_SetWindowMouseGrab(window, false);
	} else {
		SDL_HideCursor();
		SDL_SetWindowRelativeMouseMode(window, true);
		SDL_SetWindowMouseGrab(window, true);
	}
	*mouse_locked = !*mouse_locked;
}

void toggle_mode(){
}


void move_player(Player* player, SDL_Keycode key) {
    double new_x, new_y;
    switch (key){
        case SDLK_W:
            new_x = player->x + cos(player->angle*DEG2RAD) * PLAYER_SPEED;
            new_y = player->y + sin(player->angle*DEG2RAD) * PLAYER_SPEED;
            break;
        case SDLK_S:
            new_x = player->x - cos(player->angle*DEG2RAD) * PLAYER_SPEED;
            new_y = player->y - sin(player->angle*DEG2RAD) * PLAYER_SPEED;
            break;
        case SDLK_A:
            new_x = player->x - cos((90 + player->angle)*DEG2RAD) * PLAYER_SPEED;
            new_y = player->y - sin((90 + player->angle)*DEG2RAD) * PLAYER_SPEED;
            break;
        case SDLK_D:
            new_x = player->x + cos((90 + player->angle)*DEG2RAD) * PLAYER_SPEED;
            new_y = player->y + sin((90 + player->angle)*DEG2RAD) * PLAYER_SPEED;
            break;
        default:
            break;
    }
    if (!check_collision(new_x, new_y)) {
        player->x = new_x;
        player->y = new_y;
    }
    return;
}

void draw_scene(SDL_Surface* surface, Player player){
    for(int i = 0; i < MAP_COLS; i++) {
        for(int j = 0; j < MAP_ROWS; j++){
            double cell_screen_x = (i * g_cell_size) - player.x + player.screen_x;
            double cell_screen_y = (j * g_cell_size) - player.y + player.screen_y;
            SDL_Rect cell = {cell_screen_x +  5,  cell_screen_y + 5, g_cell_size - 5, g_cell_size - 5};
            if (map[j][i] != 0) {
                switch(map[j][i]) {
                    case 1:  wall_color = RED;  break; //red
                    case 2:  wall_color = GREEN;  break; //green
                    case 3:  wall_color = BLUE;   break; //blue
                    case 4:  wall_color = YELLOW;  break; //white
                    default: wall_color = WHITE; break; //yellow
                }
                SDL_FillSurfaceRect(surface, &cell, wall_color);
            }
            else {
                SDL_FillSurfaceRect(surface, &cell, BLACK);
            }
        }
    }
}

void draw_player(SDL_Surface* surface, Player player) {
    SDL_Rect player_rect = {player.screen_x, player.screen_y, PLAYER_SIZE, PLAYER_SIZE};
    SDL_FillSurfaceRect(surface, &player_rect, GREEN);
}


void draw_rays_2D(SDL_Surface* surface, Player player) {
    double angle = player.angle;
    int cell_x, cell_y;
    for (double i = angle - FOV/2; i < angle + FOV/2; i += FOV_STEP) {
        bool wall_detected = false;
        double ray_x = player.x;
        double ray_y = player.y;
        double ray_screen_x = player.screen_x;
        double ray_screen_y = player.screen_y;


        while (!wall_detected) {
            if (ray_screen_x > SCENE_WIDTH || ray_screen_y > SCENE_HEIGHT){
            }
            cell_x = ray_x / g_cell_size;
            cell_y = ray_y / g_cell_size;
            if (map[cell_y][cell_x] != 0) {
                wall_detected = true;
                continue;
            }
            ray_screen_x += cos(i*DEG2RAD) * RAY_STEP; 
            ray_screen_y += sin(i*DEG2RAD) * RAY_STEP;

            ray_x += cos(i*DEG2RAD) * RAY_STEP; 
            ray_y += sin(i*DEG2RAD) * RAY_STEP;


            SDL_Rect point = {ray_screen_x, ray_screen_y, 1, 1};
            SDL_FillSurfaceRect(surface, &point, RAYS_COLOR);
        }
    }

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

        // check which cell is the ray in right now
        cell_x = ray_x / g_cell_size;
        cell_y = ray_y / g_cell_size;

        if (map[cell_y][cell_x] != 0) {
            wall_detected = true;
        
            switch(map[cell_y][cell_x]) {
                case 1:  wall_color = RED;  break; //red
                case 2:  wall_color = GREEN;  break; //green
                case 3:  wall_color = BLUE;   break; //blue
                case 4:  wall_color = YELLOW;  break; //white
                default: wall_color = WHITE; break; //yellow
            }
            return sqrt(pow(ray_x - player.x, 2) + pow(ray_y - player.y, 2));
        }
        else {
            ray_x += cos(angle) * RAY_STEP; 
            ray_y += sin(angle) * RAY_STEP;
            if (g_mode == MODE_2D) {
                SDL_Rect ray_point = {ray_x, ray_y, 5, 2};
                SDL_FillSurfaceRect(surface, &ray_point, GREEN);
            }
        }
    }
    return -1;
}

void draw_line(SDL_Surface* surface, double x, double height) {
    SDL_Rect line = {x, HEIGHT/2 - height/2, WALL_WIDTH, height};
    SDL_FillSurfaceRect(surface, &line, wall_color);
}

void zoom_scene(float y, Player* player) {
    if (y < 0 && g_cell_size > 14){
        player->x = player->x/g_cell_size * (g_cell_size - ZOOM_FACTOR);
        player->y = player->y/g_cell_size * (g_cell_size - ZOOM_FACTOR);
        g_cell_size -= ZOOM_FACTOR;
    } else if (y > 0 && g_cell_size < 74) {
        player->x = player->x/g_cell_size * (g_cell_size + ZOOM_FACTOR);
        player->y = player->y/g_cell_size * (g_cell_size + ZOOM_FACTOR);
        g_cell_size += ZOOM_FACTOR;
    }
}



void draw_FOV(SDL_Surface* surface, Player player){
    
    double angle = player.angle;

    // for each angle on the field of view
    for(double i = angle - FOV/2; i < angle + FOV/2; i++){
        double distance = GetWallDistance(player, i, surface);

        if (distance > 0){
            //printf("for angle %f, distance: %f\n", i, distance);
            double d = HEIGHT/(2 * tanf((FOV*DEG2RAD)/2));  // projection constant
            double half_len = (g_cell_size * d) / distance;
            double x = WIDTH/2 - (angle - i) * 12;

            draw_line(surface, x, half_len);
        }

    }
}


int main() {

    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Ray Casting", WIDTH, HEIGHT, 0);
    SDL_Surface *surface = SDL_GetWindowSurface(window);
    SDL_HideCursor();
    SDL_SetWindowMouseGrab(window, true);
    SDL_SetWindowRelativeMouseMode(window, true);

	Player player = {19*INIT_CELL_SIZE, 19*INIT_CELL_SIZE, 180, WIDTH/2, HEIGHT/2};

    float xrel, yrel;
    bool mouse_locked = true;
    int running = 1;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type){
                case SDL_EVENT_QUIT:
                    running = 0;
                    break;
                case SDL_EVENT_MOUSE_MOTION:
                    if (mouse_locked) {
                        move_mouse(event.motion.xrel, &player);
                    }
                    break;
                case SDL_EVENT_MOUSE_WHEEL:
                    if (g_mode == MODE_2D)
                    {
                        zoom_scene(event.wheel.y, &player);
                    }
                    break;
                case SDL_EVENT_KEY_DOWN:
                    switch (event.key.key){
                        case SDLK_W:
                        case SDLK_S:
                        case SDLK_A:
                        case SDLK_D:
                            move_player(&player, event.key.key);
                            break;
                        case SDLK_M:
                          	g_mode = g_mode == MODE_2D? MODE_3D: MODE_2D;
                            break;
                        case SDLK_LCTRL:
                            toggle_mouse(window, &mouse_locked);
                            break;
                        default:
                            break;
                    } 
            }
        }

        SDL_Rect rect = {0, 0, WIDTH, HEIGHT};
        SDL_FillSurfaceRect(surface, &rect, GRAY);
        
        if (g_mode == MODE_2D){
            draw_scene(surface, player);
            draw_player(surface, player);
            draw_rays_2D(surface, player);
        } else if (g_mode == MODE_3D) {
            draw_FOV(surface, player);
        }

        SDL_UpdateWindowSurface(window);
        SDL_Delay(10);
    }

    return 0;
}

