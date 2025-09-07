
//window constants
#define WIDTH 3000
#define HEIGHT 1800
#define FPS 60
#define WINDOW_NAME "Boids"

//fonts
#define FONT_NAME "font.ttf"
#define FONT_SIZE 40

//images
#define MAX_IMAGES 10
#define MAX_FILE_LEN 50

//triganometry
#define PI 3.14159269
#define to_radians(a) a*(PI/180)
#define from_radians(r) r*(180/PI)

//public macro functions
void set_colour(unsigned char r,unsigned char g,unsigned char b,unsigned char a);
void clear_screen();
void draw_line(int x1,int y1,int x2,int y2);

//public functions
double distance(int x1, int y1, int x2, int y2);
int draw_png(char* file, int x,int y, int angle);
void quit();
int init();
void tick();
void toggle_fullscreen();
void draw_rect(int x, int y, int width, int height);
void draw_circle(int cx, int cy, int radius);
void draw_text(char *text, int x, int y);
void draw_tri(int x1, int y1, int x2, int y2, int x3, int y3);