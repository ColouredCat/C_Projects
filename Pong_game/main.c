
/*
PONG
A simple pong game for 2 players made using SDL2
Made by Robert Jordan
*/

//import libraries
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <time.h>

//define contants
#define WIDTH 1000
#define HEIGHT 600
#define FPS 60
#define WINDOW_NAME "Pong"

#define BALL_WIDTH 10
#define BALL_HEIGHT 10
#define BALL_SPEED 4

#define PADEL_DISTANCE 50
#define PADEL_WIDTH 18
#define PADEL_HEIGHT 80
#define PLAYER_SPEED 8

#define BACKGROUND_COLOUR 50
#define PADEL_COLOUR 255

#define FONT_COLOUR 180
#define FONT_SIZE 50
#define FONT_NAME "alphbeta.ttf"

//create window
SDL_Window *window;
SDL_Renderer *renderer;
TTF_Font *font;

//create ball and both players
struct ball {
    int x;
    int y;
    int direction;
};
struct ball ball;

struct padel {
    int x;
    int y;
    int score;
};
struct padel player;
struct padel player2;

void draw_text(char *text, int x, int y){
    SDL_Color colour = {FONT_COLOUR, FONT_COLOUR, FONT_COLOUR};

    SDL_Surface* surface = TTF_RenderText_Solid(font, text, colour); 
    SDL_Texture* message = SDL_CreateTextureFromSurface(renderer, surface);

    SDL_Rect message_rect;
    message_rect.x = x;
    message_rect.y = y;
    message_rect.w = FONT_SIZE;
    message_rect.h = FONT_SIZE;
    SDL_RenderCopy(renderer, message, NULL, &message_rect);

    SDL_FreeSurface(surface);
    SDL_DestroyTexture(message);
}

void draw_rect(int x, int y, int width, int height){
    SDL_Rect rect;
    rect.x = x;
    rect.y = y;
    rect.w = width;
    rect.h = height;
    SDL_SetRenderDrawColor(renderer, PADEL_COLOUR, PADEL_COLOUR, PADEL_COLOUR, 255);
    SDL_RenderFillRect(renderer, &rect);
}

int is_touching_ball(struct padel padel){
    if (ball.x < padel.x + PADEL_WIDTH && ball.x > padel.x) {
        if (ball.y < padel.y + PADEL_HEIGHT && ball.y > padel.y){
            return 1;
        }
    }
    return 0;
}

int event_loop(){
    SDL_Event event;
    while (SDL_PollEvent(&event)){
        if (event.type == SDL_QUIT){
            SDL_DestroyWindow(window);
            SDL_DestroyRenderer(renderer);
            TTF_CloseFont(font);
            SDL_Quit(); 
            return 0;
        } else if (event.type == SDL_KEYDOWN){

            //player 1 moves using up and down
            if (event.key.keysym.sym == SDLK_UP){
                player2.y -= PLAYER_SPEED;
            } else if (event.key.keysym.sym == SDLK_DOWN){
                player2.y += PLAYER_SPEED;
            }
            //player 2 moves using w and s
            if (event.key.keysym.sym == SDLK_w){
                player.y -= PLAYER_SPEED;
            } else if (event.key.keysym.sym == SDLK_s){
                player.y += PLAYER_SPEED;
            }          
        }
    }
    return 1;
}

int init(){
    //set seed for random numbers
    time_t time = clock();
    srand(time);

    //start SDL and throw an error if it failed
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL failed to initialise: %s\n", SDL_GetError());
        return 1;
    }

    //start TTF and throw an error if it failed
    if (TTF_Init() != 0) {
        fprintf(stderr, "TTF failed to initialise: %s\n", SDL_GetError());
        return 1;
    }

    //open font
    font = TTF_OpenFont(FONT_NAME, FONT_SIZE);
    if (font == NULL){
        fprintf(stderr, "Font failed to open: %s\n", SDL_GetError());
        TTF_CloseFont(font);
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
        TTF_CloseFont(font);
        return 1;
    }
    if (renderer == NULL) {
        fprintf(stderr, "SDL renderer failed to initialise: %s\n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_CloseFont(font);
        return 1;
    }

    return 0;
}

void reset_game(){
    //the ball starts in the middle of the screen
    ball.x = floor(WIDTH / 2);
    ball.y = floor(HEIGHT / 2);
    ball.direction = rand()%4;
    
    //player starts PADEL_DTSTANCE from the left
    player.x = PADEL_DISTANCE;
    player.y = floor(HEIGHT / 2);

    //enemy starts PADEL_DTSTANCE from the right
    player2.x = WIDTH - PADEL_DISTANCE;
    player2.y = floor(HEIGHT / 2);
    
    //clear screen
    SDL_SetRenderDrawColor(renderer, BACKGROUND_COLOUR, BACKGROUND_COLOUR, BACKGROUND_COLOUR, 255);
    SDL_RenderClear(renderer);

    draw_rect(ball.x, ball.y, BALL_WIDTH, BALL_HEIGHT);
    draw_rect(player.x, player.y, PADEL_WIDTH, PADEL_HEIGHT);
    draw_rect(player2.x, player2.y, PADEL_WIDTH, PADEL_HEIGHT);

    SDL_Delay(1000);
}

void move_ball(){
    if (ball.direction == 4){
        ball.direction = 0;
    }
    if (ball.direction == 0) { //up and right
        ball.x += BALL_SPEED;
        ball.y -= BALL_SPEED;
    } else if (ball.direction == 1) { //down and right
        ball.x += BALL_SPEED;
        ball.y += BALL_SPEED;
    } else if (ball.direction == 2) { //down and left
        ball.x -= BALL_SPEED;
        ball.y += BALL_SPEED;
    } else if (ball.direction == 3) { //up and left
        ball.x -= BALL_SPEED;
        ball.y -= BALL_SPEED;
    }
    
    //bounce at the edges of the screen
    if (ball.y > HEIGHT || ball.x > WIDTH || 0 > ball.y || 0 > ball.x) {
        ball.direction += 1;
    }
}

void limit_players(){
    //stops players going of the lop of the screen
    if (player.y < 0){
        player.y = 1;
    } else if (player2.y < 0){
        player2.y = 1;
    }
    //stops players going of the bottom of the screen
    else if (player.y + PADEL_HEIGHT > HEIGHT){
        player.y = HEIGHT - PADEL_HEIGHT;
    } else if (player2.y + PADEL_HEIGHT > HEIGHT){
        player2.y = HEIGHT - PADEL_HEIGHT;
    }
}

void scoring(){
    if (ball.x > WIDTH){
        player.score += 1;
        reset_game();
    } else if (ball.x < 0){
        player2.score += 1;
        reset_game();
    }
}

void draw_scores(){
    //draw player 1's score in the top left corner
    char score_text[3];
    sprintf(score_text, "%i", player.score);
    draw_text(score_text, floor(WIDTH/4), floor(HEIGHT/4));

    //draw player 2's score in the top right corner
    sprintf(score_text, "%i", player2.score);
    draw_text(score_text, WIDTH - floor(WIDTH/4), floor(HEIGHT/4));
}

int main (int argc, char **argv)
{
    //inizialize
    int error = init();
    if (error) { return 1; }

    reset_game();

    int is_running = 1;
    while (is_running) {
        //clear screen
        SDL_SetRenderDrawColor(renderer, BACKGROUND_COLOUR, BACKGROUND_COLOUR, BACKGROUND_COLOUR, 255);
        SDL_RenderClear(renderer);

        draw_scores();

        //draw and move the ball
        move_ball();
        draw_rect(ball.x, ball.y, BALL_WIDTH, BALL_HEIGHT);

        //bounce ball if touching a padel
        if (is_touching_ball(player) || is_touching_ball(player2)){
            ball.direction += 1;
        }

        //draw players
        draw_rect(player.x, player.y, PADEL_WIDTH, PADEL_HEIGHT);
        draw_rect(player2.x, player2.y, PADEL_WIDTH, PADEL_HEIGHT);

        //check for input
        is_running = event_loop();

        //stop players going of the screen
        limit_players();

        SDL_RenderPresent(renderer);
        SDL_Delay(1000/FPS);

        //check if anyone has got a point
        scoring();
    }

    return 0;
}