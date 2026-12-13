#include <stdio.h>
static long long many_i(int a1,int a2,int a3,int a4,int a5,int a6,int a7,int a8,int a9,int a10,int a11,int a12) {
    return a1*1LL + a2*2LL + a3*3LL + a4*4LL + a5*5LL + a6*6LL + a7*7LL + a8*8LL + a9*9LL + a10*10LL + a11*11LL + a12*12LL;
}
static double many_d(double d1,double d2,double d3,double d4,double d5,double d6,double d7,double d8,double d9,double d10) {
    return d1 + d2*2 + d3*3 + d4*4 + d5*5 + d6*6 + d7*7 + d8*8 + d9*9 + d10*10;
}
int main(void) {
    long long ri = many_i(1,2,3,4,5,6,7,8,9,10,11,12);
    double rd = many_d(1,2,3,4,5,6,7,8,9,10);
    printf("t27:%lld,%.1f\n", ri, rd);
    return (ri == 650 && rd == 385.0) ? 0 : 1;
}
