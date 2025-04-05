
#include "utill.h"
#include <math.h>
#include <stdlib.h>

double to_nearest(double n, int nearest){
    n /= nearest;
    if (floor(n) != n){
        n -= floor(n);
    }
    return n * nearest;
}

int randint(int min, int max){
    int n = 0;
    //regenerate the length until it is with the bounds
    while (n <= min){
        n = rand();
        //limit the number at max
        n = (n % max) + 1;
    }
    return n;
}

double randfloat(double min, double max){
    double n = 0;
    //regenerate n util it is whithin range
    while (n <= min){
        //generate float between 0 and 1
        n = rand() / (pow(2,31) -1);
        n *= max;
    }
    
    return n;
}

double distance(int x1, int y1, int x2, int y2){
    int xdiff = abs(x1-x2);
    int ydiff = abs(y1-y2);
    double dist = sqrt(pow(xdiff, 2)+pow(ydiff, 2));
    return dist;
}