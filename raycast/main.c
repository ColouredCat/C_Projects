
/*
RAYCAST
A program using SDL to cast rays from a point
Written by Robert Jordan
*/

//import libraries
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <time.h>
#include <math.h>

//define contants
#define WIDTH 800
#define HEIGHT 480
#define FPS 60
#define WINDOW_NAME "Raycaster"

#define PI 3.14159265

//create window
SDL_Window *window;
SDL_Renderer *renderer;
TTF_Font *font;

//raycast controler
struct controler{
    int angle,speed,max_angle;
    float x, y;
};
struct controler ctrl;

//define a grid of cells for the rays to collide with
#define GRID_WIDTH 10
#define GRID_HEIGHT 6
#define CELL_SIZE 80

const int grid[GRID_HEIGHT][GRID_WIDTH] ={{1,1,1,1,1,1,1,1,1,1},
                                          {1,0,0,0,0,1,0,0,0,1},
                                          {1,1,1,1,0,1,0,1,0,1},
                                          {1,0,0,0,0,1,0,1,0,1},
                                          {1,0,1,0,0,0,0,0,0,1},
                                          {1,1,1,1,1,1,1,1,1,1}};

void draw_rect(int x, int y, int width, int height){
    SDL_Rect rect;
    rect.x = x;
    rect.y = y;
    rect.w = width;
    rect.h = height;
    SDL_RenderFillRect(renderer, &rect);
}

int event_loop(){
    SDL_Event event;
    while (SDL_PollEvent(&event)){
        if (event.type == SDL_QUIT){
            SDL_DestroyWindow(window);
            SDL_DestroyRenderer(renderer);
            SDL_Quit(); 
            return 0;
        } else if (event.type == SDL_KEYDOWN){
            //change the raycast angle
            if (event.key.keysym.sym == SDLK_RIGHT){
                ctrl.angle += ctrl.speed;
            } else if (event.key.keysym.sym == SDLK_LEFT){
                ctrl.angle -= ctrl.speed;
            } 
            
            //move the direction of angle + max_angle/2
            if (event.key.keysym.sym == SDLK_UP){
                ctrl.y -= cos((ctrl.angle + ctrl.max_angle/2)/(180/PI)) * ctrl.speed;
                ctrl.x += sin((ctrl.angle + ctrl.max_angle/2)/(180/PI)) * ctrl.speed;
            } else if (event.key.keysym.sym == SDLK_DOWN){
                ctrl.y += cos((ctrl.angle + ctrl.max_angle/2)/(180/PI)) * ctrl.speed;
                ctrl.x -= sin((ctrl.angle + ctrl.max_angle/2)/(180/PI)) * ctrl.speed;
            }
        }
    }
    return 1;
}

int init(){

    //start SDL and throw an error if it failed
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL failed to initialise: %s\n", SDL_GetError());
        return 1;
    }
    
    //create the window and renderer
    window = SDL_CreateWindow(WINDOW_NAME,
			    SDL_WINDOWPOS_UNDEFINED, 
			    SDL_WINDOWPOS_UNDEFINED, 
			    WIDTH,
			    HEIGHT,
			    0); 
    renderer = SDL_CreateRenderer(window, -1
                , SDL_RENDERER_ACCELERATED);

    //throw an error if either failed
    if (window == NULL) {
        fprintf(stderr, "SDL window failed to initialise: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        return 1;
    }
    if (renderer == NULL) {
        fprintf(stderr, "SDL renderer failed to initialise: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        return 1;
    }

    return 0;
}

int draw_line(int angle, int length, float x, float y){
    // y change is cos(angle in radians)
    // x change is sin(angle in radians)
    float y_change = cos(angle/(180/PI));
    float x_change = sin(angle/(180/PI));
    int x_int, y_int;
    int cell_x, cell_y;

    for (int i = 0; i < length; i++){
        SDL_SetRenderDrawColor(renderer, 200,0,0, 255);
        //round down to the nearest integer before drawing
        x_int = floor(x);
        y_int = floor(y);
        draw_rect(x,y,1,1);
        x += x_change;
        y -= y_change;

        //check if on a cell boundry
        if (x_int % CELL_SIZE == 0 || y_int % CELL_SIZE == 0){

            cell_x = floor(x/CELL_SIZE);
            cell_y = floor(y/CELL_SIZE);
            //check if cell is coloured
            if (grid[cell_y][cell_x] == 1){
                SDL_SetRenderDrawColor(renderer, 0,0,200, 255);
                //mark the point of colission
                x -= x_change*2;
                y += y_change*2;
                draw_rect(x,y,4,4);
                return i;
            }
        }
    }
}

void raycast(float x, float y, int start, int end, int interval){
    //cast a ray every interval degrees starting
    //from origin x, y and at angle start to end
    int length;
    int width = floor(WIDTH/abs(start - end));
    int pos = 0;
    for (int i = start; i < end; i += interval){
        //record the length of each line
        length = draw_line(i, 1000, x, y);
        SDL_SetRenderDrawColor(renderer, 200,200,200, 255);
        //draw_rect(width*pos, 0, width, HEIGHT-length*3);
        pos++;
    }
}

int main (int argc, char **argv) {
    //inizialize
    int error = init();
    if (error) { return 1; }

    //asign initial values to variables
    ctrl.x = 200;
    ctrl.y = 120;
    ctrl.angle = -45;
    ctrl.speed = 1;
    ctrl.max_angle = 90;
    
    int running = 1;
    while (running) {
        //draw background
        SDL_SetRenderDrawColor(renderer, 50,170,4, 255);
        SDL_RenderClear(renderer);

        running = event_loop();
        SDL_SetRenderDrawColor(renderer, 200,0,0, 255);
        raycast(ctrl.x, ctrl.y,ctrl.angle
                    ,ctrl.angle+ctrl.max_angle,1);

        //draw the grid
        SDL_SetRenderDrawColor(renderer, 0,220,100, 255);
        for (int y = 0; y < GRID_HEIGHT; y++){
            for (int x = 0; x < GRID_WIDTH; x++){
                if (grid[y][x]){
                    draw_rect(x*CELL_SIZE, y*CELL_SIZE, CELL_SIZE, CELL_SIZE);
                }
            }
        }

        //update screen
        SDL_RenderPresent(renderer);
    }
    
}