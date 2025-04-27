
gcc -c *.c 
gcc *.o -o raycast  -Werror -lSDL2  -lm -I/usr/include/SDL2 -D_REENTRANT 
rm *.o
./raycast