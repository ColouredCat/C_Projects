
//BOIDS
//A simulation of the movement of birds and other flocks
//By Robert Jordan

#include "graphics.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <SDL2/SDL.h>

#define MAX_BOIDS 160
#define BOID_WIDTH 8
#define BOID_LENGTH 14
#define MOVE_SPEED 3
#define TURN_SPEED 1

//define a region of the screen where boids can't be seen
//but don't wrap to the other side, making the transition smooth
#define DEAD_SCREEN 20

//rule 1 settings
#define MIN_DETECT_DISTANCE 200

//have a variety of nice shades of blue to choose from
#define COLOURS 3
const int colours[3][COLOURS] = {{60, 45, 224}, {109, 100, 209}, {46, 24, 161}};

//main boid struct
struct boid{
    double x, y;
    double heading;
    unsigned char colour;
    double cos, sin;
};

struct boid boids[MAX_BOIDS];

int check_exit(){
    SDL_Event event;
    while (SDL_PollEvent(&event)){
        if (event.type == SDL_QUIT || event.type == SDL_KEYDOWN){
            return 0;
        }
    }
    return 1;
}

void create_boids(){
    //generate random positions, headings and colours for the boids
    //rand() is seeded with srand() in init(), so we don't need to do anything
    for (int i = 0; i < MAX_BOIDS; i++){
        boids[i].x = rand() % WIDTH;
        boids[i].y = rand() % HEIGHT;
        boids[i].heading = rand() % 360;
        boids[i].colour = rand() % COLOURS;
    }
}

double to_nearest(double n, int nearest){
    n /= nearest;
    if (floor(n) != n){
        n -= floor(n);
    }
    return n * nearest;
}

void move_boid(int i){
    //add 90 to the heading of the boid when moving it, so it move in the direction 
    //the head of the triangle is pointing
    double delta_x = boids[i].cos * MOVE_SPEED;
    double delta_y = boids[i].sin * MOVE_SPEED;
    boids[i].x += delta_x;
    boids[i].y -= delta_y;

    //round the object's angle to the nearest 45 as tan behaves poorly above it
    double a = tan(to_radians(to_nearest(360-boids[i].heading, 45)));
    //if the object goes out of dead screen, bring them out the oposite side
    //if the object goes offscreen, wait until they are fully onscreen to start detection 
    if (boids[i].y <= 0-DEAD_SCREEN){
        boids[i].y = HEIGHT+DEAD_SCREEN;
        boids[i].x += a*HEIGHT;
    } else if (boids[i].y >= HEIGHT+DEAD_SCREEN){
        boids[i].y = 0-DEAD_SCREEN;
        boids[i].x += a*HEIGHT;
    } else if (boids[i].x <= 0-DEAD_SCREEN){
        boids[i].x = WIDTH+DEAD_SCREEN;
        boids[i].y += a*WIDTH;
    } else if (boids[i].x >= WIDTH+DEAD_SCREEN){
        boids[i].x = 0-DEAD_SCREEN;
        boids[i].y += a*WIDTH;
    }
}

void draw_boid(int i){
    //work out all of the points of the triangle by drawing 3 right angle triangles
    //as it is isosceles, the firt two are identical, represted by delta_x and y 
    //the last is represented by delta_x2 and y2
    double delta_y = sin(to_radians(boids[i].heading)) * BOID_WIDTH/2;
    double delta_x = cos(to_radians(boids[i].heading)) * BOID_WIDTH/2;

    double delta_y2 = boids[i].sin * BOID_LENGTH;
    double delta_x2 = boids[i].cos * BOID_LENGTH;

    //draw the boid
    set_colour(colours[boids[i].colour][0], colours[boids[i].colour][1], colours[boids[i].colour][2], 255);
    draw_tri(boids[i].x - delta_x, boids[i].y + delta_y,
             boids[i].x + delta_x, boids[i].y - delta_y,
             boids[i].x + delta_x2, boids[i].y - delta_y2);
}

void rule_1(int i){
    // Rule 1 : Avoid other boids
    // Start by checking each boid to see if it is in the minimun distnace
    // And finding the closest one
    int delta_x1, delta_y1;
    double dist, delta_x2, delta_y2, dot_product;;

    for (int j = 0; j < MAX_BOIDS; j++){
        //first mesure distance
        delta_x1 = abs(boids[i].x-boids[j].x);
        delta_y1 = abs(boids[i].y-boids[j].y); 
        dist = sqrt(pow(delta_x1, 2)+pow(delta_y1, 2));
        
        //check we are not comparing the same two boids
        //and the boid is in detection range
        if (!(dist > MIN_DETECT_DISTANCE || dist < 1)){
            //now calculate the dot product
            dot_product = delta_x1*delta_x2 + delta_y1*delta_y2;
            delta_x2 = boids[i].cos * dist;
            delta_y2 = boids[i].sin * dist;

            //divide it by the dot product with an angle of 0 (curent heading)
            dot_product /= dist*dist;
            
            //turn to the correct heading
            if(dot_product > 0){
                boids[i].heading -= TURN_SPEED;
            } else if (dot_product < 0){
                boids[i].heading += TURN_SPEED;
            }
            //printf("%f\n", dot_product);
        }
    }
}

double average_heading(){
    //calculate the average direction of the boids overall
    double average = 0;
    for (int i = 0; i < MAX_BOIDS; i++){
        average += boids[i].heading;
    }
    average /= MAX_BOIDS;
    return average;
}

void rule_2(int i, double av_heading){
    // Rule two : Angle towards the average heading of all boids
    if (boids[i].heading > av_heading){
        boids[i].heading -= TURN_SPEED;
    } else if (boids[i].heading < av_heading){
        boids[i].heading += TURN_SPEED;
    }
}

void center_of_mass(int* x, int* y){
    for (int i = 0; i < MAX_BOIDS; i++){
        *x += floor(boids[i].x);
        *y += floor(boids[i].y);
    }
    *x /= MAX_BOIDS;
    *y /= MAX_BOIDS;
}

void rule_3(int i, double av_x, double av_y){
    // Rule 3 : move towards the center of mass
    // calculate the angle to aim for
    double delta_x = abs(boids[i].x - av_x);
    double delta_y = abs(boids[i].y - av_y);
    double a = from_radians(atan(delta_y/delta_x));
    //printf("%f\n", a);

    if (a > boids[i].heading){
        boids[i].heading += TURN_SPEED;
    } else if (a < boids[i].heading){
        boids[i].heading -= TURN_SPEED;
    }
}

void update_boids(){
    double av_heading = average_heading();
    int av_x = 0;
    int av_y = 0;
    center_of_mass(&av_x, &av_y);

    for (int i = 0; i < MAX_BOIDS; i++){
        //calculate the sin and cos of the boids heading
        //so it only has to be calculated once

        boids[i].cos = cos(to_radians((boids[i].heading+90)));
        boids[i].sin = sin(to_radians((boids[i].heading+90)));

        rule_1(i);
        rule_2(i, av_heading);
        rule_3(i, av_x, av_y);
        move_boid(i);
        draw_boid(i);
    }
    /*rule_1(1);
    int x, y;
    SDL_GetMouseState(&x, &y);
    boids[0].x = x;
    boids[0].y = y;*/
    //printf("%i, %i\n", av_x, av_y);
}

int main(){
    if (!init()) {return -1;}
    int running = 1;

    create_boids();

    while (running){
        running = check_exit();
        update_boids();

        set_colour(0,0,0,255);
        tick();
    }

    quit();
    return 0;
}