
#include <SDL2/SDL.h>
#include "game.h"
#include "lib/graphics.h"
#include "lib/audio.h"

int key_pressed(){
    SDL_Event event;
    while (SDL_PollEvent(&event)){
        //properly close window
        if (event.type == SDL_QUIT){
            return -1;
        }   

        if (event.type == SDL_KEYUP){
            //also quit on escape
            if (event.key.keysym.sym == SDLK_ESCAPE){
                return -1;
            } else{
                return 1;
            }
        }
    }
    return 0;
}

void draw_title(){
    draw_text("ASTROIDS", WIDTH/2, HEIGHT/3);
    draw_text("PRESS ANY KEY TO START", WIDTH/2, HEIGHT/2);
    draw_score();
}

int main(){
    //inizialize
    if (!init()) { return -1; }
    if (!audio_init()) { return -1; }
    int event = 0;
    int is_running = 1;
    create_astroids();

    while (is_running){
        event = key_pressed();
        update_objects();
        draw_title();

        //start game on keypress
        if (event == 1){
            game();
            stop_music();
            create_astroids();
        } else if(event == -1){
            is_running = 0;
        }

        tick();
    }

    quit();
    audio_quit();
    return 0;
}