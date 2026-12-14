#include <stdio.h>
int main(void) {
    int vals[] = {1000,900,500,400,100,90,50,40,10,9,5,4,1};
    const char *syms[] = {"M","CM","D","CD","C","XC","L","XL","X","IX","V","IV","I"};
    int n = 1994;
    printf("t191:");
    for (int i = 0; i < 13; ++i) while (n >= vals[i]) { printf("%s", syms[i]); n -= vals[i]; }
    printf("\n");
    return 0;
}
