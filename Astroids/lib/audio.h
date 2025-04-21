
#define MAX_EFFECTS 5
#define MAX_FILE_LEN 50
#define AUDIO_CHANNELS 2
#define SAMPLE_SIZE 1024

int play_sfx(char* file, int channel);
int play_music(char* file);
void stop_music();
int audio_init();
void audio_quit();