#include <stdio.h>
#define CAT2(a, b) a##b
#define CAT(a, b) CAT2(a, b)
#define STR2(x) #x
#define STR(x) STR2(x)
#define VER 9
int main(void) {
    int CAT(val_, VER) = 909;
    printf("t243:%d,%s\n", val_9, STR(CAT(m, VER)));
    return 0;
}
