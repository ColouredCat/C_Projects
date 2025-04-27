
/*
RAYCAST
A program using SDL to cast rays from a point
Written by Robert Jordan
*/

//import libraries
#include <stdio.h>
#include <SDL2/SDL.h>
#include <time.h>
#include <math.h>
#include "utill.h"

//define contants
#define WIDTH 1920
#define HEIGHT 1080
#define FPS 60
#define WINDOW_NAME "Raycaster"

//create window
SDL_Window *window;
SDL_Renderer *renderer;

//raycast controler
struct controler{
    int max_angle;
    float x, y, angle,speed;
};
struct controler ctrl;

//define a grid of cells for the rays to collide with
#define GRID_WIDTH 10
#define GRID_HEIGHT 6
#define CELL_SIZE 80

unsigned char colour[3];

const unsigned char colours[3][3] = {
{255,0,0},
{0,255,0},
{127,127,0}};

const unsigned char grid[GRID_HEIGHT][GRID_WIDTH] = {
{2,2,2,2,2,1,1,1,1,2},
{1,0,0,0,0,3,0,0,0,2},
{1,1,1,1,0,3,0,3,0,2},
{1,0,0,0,0,3,0,3,0,2},
{2,0,1,0,0,0,0,0,0,2},
{2,2,2,3,3,3,1,1,1,2}};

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
        }
    }
    //look for key presses
    const unsigned char *key = SDL_GetKeyboardState(NULL);

    //change the raycast angle
    if (key[SDL_SCANCODE_RIGHT]){
        ctrl.angle += ctrl.speed;
    }

    if (key[SDL_SCANCODE_LEFT]){
        ctrl.angle -= ctrl.speed;
    }

    const float move_angle = ctrl.angle + ctrl.max_angle/2;
    
    //move the direction of angle + max_angle/2
    if (key[SDL_SCANCODE_UP]) {
        ctrl.y -= cos(to_radians(move_angle)) * ctrl.speed;
        ctrl.x += sin(to_radians(move_angle)) * ctrl.speed;
    }

    if (key[SDL_SCANCODE_DOWN]) {
        ctrl.y += cos(to_radians(move_angle)) * ctrl.speed;
        ctrl.x -= sin(to_radians(move_angle)) * ctrl.speed;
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

int draw_line(float angle, int length, float x, float y){
    // y change is cos(angle in radians)
    // x change is sin(angle in radians)
    float y_change = cos(to_radians(angle));
    float x_change = sin(to_radians(angle));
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
            if (grid[cell_y][cell_x] != 0){
                //get the colour of the cell
                colour[0] = colours[grid[cell_y][cell_x]-1][0];
                colour[1] = colours[grid[cell_y][cell_x]-1][1];
                colour[2] = colours[grid[cell_y][cell_x]-1][2];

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

void raycast(float x, float y, int start, int end, float interval){
    //cast a ray every interval degrees starting
    //from origin x, y and at angle start to end
    int l;
    int width = floor(WIDTH/abs((start/interval) - (end/interval)));
    int pos = 0;

    for (float i = start; i < end; i += interval){
        //record the length of each line
        l = draw_line(i, 1000, x, y);

        //draw vertical line
        SDL_SetRenderDrawColor(renderer, colour[0],colour[1], colour[2], 255);
        l = HEIGHT-l*3;
        if (l < 0){
            l = 0;
        }

        draw_rect(width*pos, HEIGHT/2 - l/2, width, l);
        pos++;
    }
}

long int time_before, time_after, time_diff, delay;

void tick(){
    SDL_RenderPresent(renderer);
    //get uptime at the end of processing frame
    time_after = SDL_GetTicks64();

    //subract the time it takes for a frame from the tick delay
    time_diff = time_after - time_before;
    delay = (long)1000/FPS - time_diff;
    if (delay > 0){
        SDL_Delay(delay);
    }

    //get uptime before processing next frame
    time_before = SDL_GetTicks64();
    SDL_RenderClear(renderer);
}

void quit(){
    //free memory of global variables
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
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

        running = event_loop();
        SDL_SetRenderDrawColor(renderer, 200,0,0, 255);
        raycast(ctrl.x, ctrl.y,ctrl.angle
                    ,ctrl.angle+ctrl.max_angle,0.5);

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
        SDL_SetRenderDrawColor(renderer, 50,170,4, 255);
        tick();
    }
    
    quit();
    SDL_Quit();
    return 0;
}