
#include "audio.h"
#include <string.h>
#include <SDL2/SDL_mixer.h>

//define buffers to store audio, saving reloading them each time they are played
Mix_Chunk* sfx_buffer[MAX_EFFECTS];
char sfx_names[MAX_EFFECTS][MAX_FILE_LEN];
Mix_Music* music;

int play_sfx(char* file, int channel){
    Mix_Chunk* sfx = NULL;

    //check if the file is already loaded, and if so play it
    for (int i = 0; i < MAX_EFFECTS; i++){
        if (strcmp(sfx_names[i], file) == 0){
            sfx = sfx_buffer[i];
            Mix_PlayChannel(channel, sfx, 0);
            return 1;
        }
    }

    //if the sound effect wasn't found, put it in the first available position 
    for (int i = 0; i < MAX_EFFECTS; i++){
        if (sfx_buffer[i] == NULL){
            //try loading the sound effect
            sfx = Mix_LoadWAV(file);
            //check if loading was succesful
            if (sfx == NULL){
                fprintf(stderr, "Failed to open sound effect : %s\n", file);
                return 0;
            }
            //save and play the sound effect
            sfx_buffer[i] = sfx;
            strcpy(sfx_names[i], file);
            Mix_PlayChannel(channel, sfx, 0);
            return 1;
        }
    }

    //if we've reached this point, there was no space for the sound effect
    fprintf(stderr, "Too many sound effects!\n");
    return 0;
}

int play_music(char* file){
    //stop music if playing currently
    if (Mix_PlayingMusic()){
        Mix_HaltMusic();
    }

    //load in music
    music = Mix_LoadMUS(file);
    //check if loading was succesful
    if (music == NULL){
        fprintf(stderr, "Failed to open %s : %s\n", file, Mix_GetError());
        return 0;
    }
    Mix_PlayMusic(music, -1);
    return 1;
}

void stop_music(){
    Mix_HaltMusic();
}

int audio_init(){
    //start the mixer subsystem
    if( Mix_OpenAudio( 44100, MIX_DEFAULT_FORMAT, AUDIO_CHANNELS, SAMPLE_SIZE) != 0 ){
        fprintf(stderr, "SDL_mixer failed to initialise: %s\n", Mix_GetError());
        return 0;
    }
    
    //initialise sound effect buffer
    for(int i = 0; i < MAX_EFFECTS; i++){
        sfx_buffer[i] = NULL;
        strcpy(sfx_names[i], " ");
    }

    return 1;
}

void audio_quit(){
    //cleanup sound effects and music
    for (int i = 0; i < MAX_EFFECTS; i++){
        Mix_FreeChunk(sfx_buffer[i]);
        sfx_buffer[i] = NULL;
    }
    Mix_FreeMusic(music);

    Mix_Quit();
}