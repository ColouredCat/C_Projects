
#define MAX_STR_LEN 30

//setup player
#define PLAYER_SIZE 50
#define PLAYER_SPEED 0.5
#define PL_TURN_SPEED 3
#define PL_VL_DECREASE 1.03
#define PL_SPAWN_DELAY 2500
#define PL_SPAWN_RADIUS 250
#define DEAD_SCREEN 50

struct ship{
    double x, y, v, angle, sina, cosa, is_dead, death_tick;
};

//setup asteroids
#define MIN_OBJECTS 13
#define MAX_OBJECTS 15

#define MIN_RADIUS 35
#define MAX_RADIUS 50
#define DESTROY_RADIUS MAX_RADIUS/4

#define MIN_SPEED 1.25
#define MAX_SPEED 1.75
#define SPEED_INCREASE 1.25

struct object{
    double x, y, angle, speed, radius;
};

//setup bullets
#define BULLET_SIZE 2
#define BULLET_SPEED 5

struct bullet {
    double x, y, angle, speed, xdist, ydist;
};

//create player, score and lives
struct ship player;
int score, high_score, lives;

//number of astroids should never exeed this limit
#define TOTAL_OBJECTS 50
struct object objs[TOTAL_OBJECTS];
double astr_dist;

//number of bullets should never exeed this limit
#define TOTAL_BULLETS 30
struct bullet blts[TOTAL_BULLETS];