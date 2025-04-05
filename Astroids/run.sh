
gcc -c *.c
gcc *.o -o asl -Wall -Werror -lSDL2 -lSDL2_ttf -lm -I/usr/include/SDL2 -D_REENTRANT 
rm *.o
./asl