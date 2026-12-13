#include <stdio.h>
static int multi_sw(int x) {
    switch (x) {
        case 1: return 11; case 2: return 12; case 3: return 13; case 4: return 14; case 5: return 15;
        case 1000: return 21; case 1001: return 22; case 1002: return 23; case 1003: return 24; case 1004: return 25;
        case -500: return 31; case -499: return 32; case -498: return 33; case -497: return 34;
        case 999999: return 41;
        default: return 0;
    }
}
int main(void) {
    int vals[] = { -501, -500, -497, 0, 1, 5, 6, 1000, 1004, 1005, 999999 };
    int s = 0;
    for (int i = 0; i < 11; i++) s = s * 7 + multi_sw(vals[i]);
    printf("t74:%d\n", s);
    return 0;
}
