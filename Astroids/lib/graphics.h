
//window constants
#define WIDTH 1920
#define HEIGHT 1080
#define FPS 60
#define WINDOW_NAME "Asteroids"
#define BG_COLOUR 0
#define FG_COLOUR 255

//fonts
#define FONT_NAME "/usr/local/games/assets/font.ttf"
#define FONT_SIZE 80

//functions
void quit();
int init();
void tick();
void toggle_fullscreen();
void clear_screen();
void draw_line(int x1, int y1, int x2, int y2);
void draw_rect(int x, int y, int width, int height);
void draw_circle(int cx, int cy, int radius);
void draw_text(char *text, int x, int y);