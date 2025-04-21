
//import libraries
#include <stdio.h>
#include <SDL2/SDL.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>
#include "lib/graphics.h"
#include "lib/utill.h"
#include "consts.h"
#include "lib/audio.h"

void limit_object(double *x, double *y, double *angle){
    //round the object's angle to the nearest 45 as tan behaves poorly above it
    double a = tan(to_radians(to_nearest(360-*(angle), 45)));
    //if the object goes off the screen, bring them out the oposite side
    //if the object goes offscreen, wait until they are fully onscreen to start detection 
    if (*y <= 0-DEAD_SCREEN){
        *y = HEIGHT+DEAD_SCREEN;
        *x += a*HEIGHT;
    } else if (*y >= HEIGHT+DEAD_SCREEN){
        *y = 0-DEAD_SCREEN;
        *x += a*HEIGHT;
    } else if (*x <= 0-DEAD_SCREEN){
        *x = WIDTH+DEAD_SCREEN;
        *y += a*WIDTH;
    } else if (*x >= WIDTH+DEAD_SCREEN){
        *x = 0-DEAD_SCREEN;
        *y += a*WIDTH;
    }
}

int touching_player(struct object o){
    double x2 = player.x;
    double y2 = player.y;

    for (int i = 0; i < PLAYER_SIZE; i++){
        //calculate distance for every point of the player
        double dist = distance(o.x, o.y, x2, y2);
        //subract radius so collisions are from the edge
        dist -= o.radius;
        //detect collision
        if (dist <= 0){
            return 1;
        }
        //move on to next point
        y2 += player.sina;
        x2 += player.cosa;
    }
    return 0;
}

int touching_bullet(struct object o){
    double dist;
    for (int i = 0; i < TOTAL_BULLETS; i++){
        //check if the bullet is intialised
        if (blts[i].speed != 0){
            //calculate distance from every astroid to the bullet
            dist = distance(o.x, o.y, blts[i].x, blts[i].y);
            //subract radius so collisions are from the edge
            dist -= o.radius;
            //destroy the bullet on collision
            if (dist <= 0){
                blts[i].speed = 0;
                blts[i].xdist = 0;
                blts[i].ydist = 0;
                return 1;
            }
        }
    }
    return 0;
}

void split_astroid(struct object *o){
    play_sfx("assets/sfx/high.wav", 1);
    //create first smaller astroid, overiding coliding one
    (*o).radius /= 2;
    (*o).angle = randint(0,360);
    (*o).speed *= SPEED_INCREASE;

    //if the astroid is too small, destroy it and add score
    if ((*o).radius <= DESTROY_RADIUS){
        (*o).speed = 0;
        score += 15;
        return;
    }

    //look for place to put 2nd astroid
    int i = 0;
    while (objs[i].speed != 0 && i < TOTAL_OBJECTS){
        i++;
    }

    //create 2nd astroid
    objs[i].x = (*o).x;
    objs[i].y = (*o).y;
    objs[i].radius = (*o).radius;
    objs[i].angle = randint(0,360);
    objs[i].speed = (*o).speed;
    score += 10;
    return;
}

void create_astroids(){
    //create MIN_OBJECTS to MAX_OBJECTS astroids
    int n = randint(MIN_OBJECTS, MAX_OBJECTS);
    for (int i = 0; i < n; i++){
        //set x and y to be on edge of screen
        objs[i].x = randint(0, WIDTH+DEAD_SCREEN);
        objs[i].y = 0-DEAD_SCREEN;

        //set size, speed and angle to random values
        objs[i].radius = randint(MIN_RADIUS, MAX_RADIUS);
        objs[i].angle = randint(0,360);
        objs[i].speed = randfloat(MIN_SPEED, MAX_SPEED);
    }
}

void create_bullet(){
    //find a location to store the bullet's information
    int i = 0;
    while (blts[i].speed != 0 && i < TOTAL_BULLETS-1){
        i++;
    }

    //set bullet to second point of player
    blts[i].x = player.x+player.cosa*PLAYER_SIZE;
    blts[i].y = player.y+player.sina*PLAYER_SIZE;

    blts[i].angle = player.angle;
    blts[i].speed = BULLET_SPEED;
}

void update_objects(){
    double dist = 0; 
    astr_dist = LONG_MAX;
    int count = 0;

    //draw non-player objects to screen
    struct object o;
    for (int i = 0; i < TOTAL_OBJECTS; i++){
        o = objs[i];
        //to save unessisary calculations, only work with initialised objects
        if (o.speed != 0){
            //move and update the object
            o.y -= sin(to_radians(o.angle)) * o.speed;
            o.x += cos(to_radians(o.angle)) * o.speed;

            limit_object(&o.x, &o.y, &o.angle);
            draw_circle(o.x, o.y, o.radius);

            //keep track of the closest object to the player
            dist = distance(o.x, o.y, player.x, player.y);
            if (astr_dist > dist){
                astr_dist = dist;
            }

            if (touching_player(o) && !player.is_dead){
                split_astroid(&o);
                //record the tick the player dies and kill them
                player.is_dead = 1;
                lives -= 1;
                player.death_tick = (double)SDL_GetTicks64();
                player.x = WIDTH/2;
                player.y = HEIGHT/2;
                player.v = 0;
                player.angle = 60;
            }
            if (touching_bullet(o)){
                split_astroid(&o);
            }

            objs[i] = o;
            count += 1;
        }
    }

    //if there are only a few objects left, create new ones
    if (count <= 3){
        create_astroids();
    }
}

void update_player(){
    //ignore normal logic if player dies
    if (player.is_dead){
        //waith PL_DEATH_DELAY ms to respawn
        double diff  = (double)SDL_GetTicks64() - player.death_tick;
        //only respawn if there are no astroids nearby
        if (diff >= PL_SPAWN_DELAY && astr_dist > PL_SPAWN_RADIUS){
            player.is_dead = 0;
        }
        return;
    }

    player.sina = sin(to_radians(player.angle));
    player.cosa = cos(to_radians(player.angle));

    //update player position from velocity and check if going off screen
    player.y += player.sina * player.v;
    player.x += player.cosa * player.v;

    //stop player accelaring forever by decreasing velocity
    player.v /= PL_VL_DECREASE;

    //calculate change of 2nd point from first
    double ychange = player.sina * PLAYER_SIZE;
    double xchange = player.cosa* PLAYER_SIZE;

    //check if the player is offscreen from the 1st point
    limit_object(&player.x, &player.y, &player.angle);

    //draw player
    draw_line( player.x, player.y, player.x+xchange, player.y+ychange);
}

void update_bullets(){
    //draw bullets to screen
    struct bullet b;
    double xchange, ychange;
    for (int i = 0; i < TOTAL_BULLETS; i++){
        b = blts[i];
        //to save unessisary calculations, only work with initialised objects
        if (b.speed != 0){
            ychange = sin(to_radians(b.angle)) * b.speed;
            xchange = cos(to_radians(b.angle)) * b.speed;
            //move and update the bullet
            b.y += ychange;
            b.x += xchange;

            limit_object(&b.x, &b.y, &b.angle);
            draw_rect(b.x, b.y, BULLET_SIZE, BULLET_SIZE);

            //keep track of distance traveled
            b.xdist += abs(xchange);
            b.ydist += abs(ychange);

            //remove bullets that have traveled a certain distance
            if (b.xdist > WIDTH || b.ydist > HEIGHT){
                b.speed = 0;
                b.xdist = 0;
                b.ydist = 0;
            }

            blts[i] = b;
        }
    }
}

int event_loop(){
    SDL_Event event;
    while (SDL_PollEvent(&event)){
        //properly close window
        if (event.type == SDL_QUIT){
            if (score > high_score){
                high_score = score;
            }
            return 0;
        }   

        if ((event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) && !player.is_dead){
            //change direcftion of ship
            if (event.key.keysym.sym == SDLK_RIGHT){
                player.angle += PL_TURN_SPEED;
            } else if (event.key.keysym.sym == SDLK_LEFT){
                player.angle -= PL_TURN_SPEED;
            }     
            //increase velocity of ship
            if (event.key.keysym.sym == SDLK_UP){
                player.v += PLAYER_SPEED;
            }     
        }

        //also quit on escape
        if (event.key.keysym.sym == SDLK_ESCAPE && event.type == SDL_KEYUP){
            if (score > high_score){
                high_score = score;
            }
            return 0;
        }  

        if (event.type == SDL_KEYUP && event.key.keysym.sym == SDLK_f){
            toggle_fullscreen();
        }

        //only fire on keyup, not keydown
        if (event.type == SDL_KEYUP && event.key.keysym.sym == SDLK_SPACE && !player.is_dead){
            create_bullet();
            play_sfx("assets/sfx/low.wav", 0);
        }
    }
    return 1;
}

void create_text(){
    //draw score in top right
    char text[MAX_STR_LEN];
    sprintf(text, "%i", score);
    draw_text(text, WIDTH - WIDTH/10, HEIGHT/10);

    //draw lives to top left
    if (lives == 3){
        draw_text("|||", WIDTH/10, HEIGHT/10);
    } else if (lives == 2){
        draw_text("||", WIDTH/10, HEIGHT/10);
    } else if (lives == 1){
        draw_text("|", WIDTH/10, HEIGHT/10);
    } else {
        //show game over screen if lives is 0
        clear_screen();
        draw_text("GAME OVER", WIDTH/2, HEIGHT/3);
        char score_msg[MAX_STR_LEN];
        sprintf(score_msg, "YOUR SCORE : %i", score);
        draw_text(score_msg, WIDTH/2, HEIGHT/2);
    }
}

void draw_score(){
    //draw high score to top left
    char text[MAX_STR_LEN];
    sprintf(text, "HIGHSCORE : %i", high_score);
    draw_text(text, WIDTH/6, HEIGHT/18);
}

void game(){
    //initialise player values
    player.x = WIDTH/2;
    player.y = HEIGHT/2;
    player.v = 0;
    player.angle = 60;
    player.is_dead = 0;
    score = 0;
    lives = 3;

    play_music("assets/sfx/beat.wav");
    create_astroids();

    int is_running = 1;
    while (is_running) {
        update_objects();
        update_player();
        update_bullets();
        create_text();
        draw_png("assets/hello_world.png", 500,500);
        is_running = event_loop();
        tick();
    }
}