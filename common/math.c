#include "math.h"
float sin(float x){
    while(x>PI) {x-=2.0*PI;}
    while(x< -PI) {x+=2.0*PI;}
    if(x>PI/2.0) {x=PI-x;}
    if(x<-PI/2.0) {x=-PI-x;}
    float x2=x*x;
    return   x
            -x*x2/6.0
            +x*x2*x2/120.0
            -x*x2*x2*x2/5040.0
            +x*x2*x2*x2*x2/362880.0;
}
float cos(float x) {
    return sin(PI/2+x);
}
float tan(float x) {
    if (0<=cos(x)&&cos(x)<=0.000001) {return sin(x)/0.000001;}
    if (-0.000001<=cos(x)&&cos(x)<=0) {return sin(x)/(-0.000001);}
    return sin(x)/cos(x);
}