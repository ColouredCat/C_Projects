
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <time.h>
#include <stdlib.h>
#include "graphics.h"

SDL_Window *window;
SDL_Renderer *renderer;
TTF_Font *font;

void quit(){
    //free memory of global variables
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_CloseFont(font);
    SDL_Quit(); 
}

long int time_before, time_after, time_diff, delay;

//add delay between frames
void tick(){
    SDL_RenderPresent(renderer);
    //get uptime at the end of processing frame
    time_after = SDL_GetTicks64();

    //subract the time it takes for a frame from the tick delay
    time_diff = time_after - time_before;
    delay = 1000/FPS - time_diff;
    if (delay > 0){
        SDL_Delay(delay);
    }

    //get uptime before processing next frame
    time_before = SDL_GetTicks64();
    clear_screen();
}

void toggle_fullscreen(){
	int flag = SDL_GetWindowFlags(window);
	int fullscreen  = flag&SDL_WINDOW_FULLSCREEN;
    if (fullscreen){
        SDL_SetWindowFullscreen(window, 0);
    } else {
        SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN);
    }
}

void clear_screen(){
    SDL_SetRenderDrawColor(renderer, BG_COLOUR, BG_COLOUR, BG_COLOUR, 0);
    SDL_RenderClear(renderer);
}

void draw_line(int x1, int y1, int x2, int y2){
    SDL_SetRenderDrawColor(renderer, FG_COLOUR,FG_COLOUR,FG_COLOUR, 0);
    SDL_RenderDrawLine(renderer, x1, y1,x2,y2);
}

void draw_rect(int x, int y, int width, int height){
    SDL_Rect rect;
    rect.x = x;
    rect.y = y;
    rect.w = width;
    rect.h = height;
    SDL_SetRenderDrawColor(renderer, FG_COLOUR,FG_COLOUR,FG_COLOUR, 255);
    SDL_RenderFillRect(renderer, &rect);
}

void draw_text(char *text, int x, int y){
    SDL_Color colour = {FG_COLOUR, FG_COLOUR, FG_COLOUR};

    SDL_Surface* surface = TTF_RenderText_Solid(font, text, colour); 
    SDL_Texture* message = SDL_CreateTextureFromSurface(renderer, surface);
    int msg_size = strlen(text);

    SDL_Rect message_rect;
    //draw text from the center
    message_rect.w = FONT_SIZE/2*msg_size;
    message_rect.h = FONT_SIZE;
    message_rect.x = x-message_rect.w/2;
    message_rect.y = y-message_rect.h/2;

    SDL_RenderCopy(renderer, message, NULL, &message_rect);

    SDL_FreeSurface(surface);
    SDL_DestroyTexture(message);
}

void draw_circle(int cx, int cy, int radius){
    SDL_SetRenderDrawColor(renderer, FG_COLOUR,FG_COLOUR,FG_COLOUR, 255);
    double xdiff, ydiff;
    //generate a point for each degree of a circle
    for (int i = 0; i < 360; i++){
        //calculate distance from (cx, cy)
        xdiff = sin(i) * radius;
        ydiff = cos(i) * radius;

        //draw point
        SDL_RenderDrawPoint(renderer, cx + xdiff, cy - ydiff);
    }
}

int init(){
    //set seed for random numbers
    time_t time = clock();
    srand(time);

    //start SDL and throw an error if it failed
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
        fprintf(stderr, "SDL failed to initialise: %s\n", SDL_GetError());
        return 0;
    }

    //start TTF and throw an error if it failed
    if (TTF_Init() != 0) {
        fprintf(stderr, "TTF failed to initialise: %s\n", SDL_GetError());
        return 0;
    }

    //open font
    font = TTF_OpenFont(FONT_NAME, FONT_SIZE);
    if (font == NULL){
        fprintf(stderr, "Font failed to open: %s\n", SDL_GetError());
        TTF_CloseFont(font);
        return 0;
    }

    //create the window and renderer
    window = SDL_CreateWindow(WINDOW_NAME,
			    SDL_WINDOWPOS_UNDEFINED, 
			    SDL_WINDOWPOS_UNDEFINED, 
			    WIDTH,
			    HEIGHT,
                SDL_WINDOW_FULLSCREEN
			    ); 
    renderer = SDL_CreateRenderer(window, -1
                , SDL_RENDERER_ACCELERATED);

    //throw an error if either failed
    if (window == NULL) {
        fprintf(stderr, "SDL window failed to initialise: %s\n", SDL_GetError());
        quit();
        return 0;
    }
    if (renderer == NULL) {
        fprintf(stderr, "SDL renderer failed to initialise: %s\n", SDL_GetError());
        quit();
        return 0;
    }

    return 1;
}