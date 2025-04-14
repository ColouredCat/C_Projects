
cd lib
gcc -c *.c
cp *.o ..
rm *.o
cd ..

gcc -c *.c
gcc *.o -o asl -Wall -Werror -lSDL2 -lSDL2_ttf -lSDL2_mixer -lm -I/usr/include/SDL2 -D_REENTRANT 
rm *.o
./asl