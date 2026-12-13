#include <stdio.h>
static int dispatch40(int k) {
    switch (k) {
        case 0: return 100; case 1: return 103; case 2: return 107; case 3: return 111;
        case 4: return 113; case 5: return 119; case 6: return 121; case 7: return 127;
        case 8: return 131; case 9: return 137; case 10: return 139; case 11: return 143;
        case 12: return 149; case 13: return 151; case 14: return 157; case 15: return 163;
        case 16: return 167; case 17: return 173; case 18: return 179; case 19: return 181;
        case 20: return 191; case 21: return 193; case 22: return 197; case 23: return 199;
        case 24: return 211; case 25: return 223; case 26: return 227; case 27: return 229;
        case 28: return 233; case 29: return 239; case 30: return 241; case 31: return 251;
        case 32: return 257; case 33: return 263; case 34: return 269; case 35: return 271;
        case 36: return 277; case 37: return 281; case 38: return 283; case 39: return 293;
        default: return -k;
    }
}
int main(void) {
    int sum = 0;
    for (int i = -2; i <= 42; i++) sum += dispatch40(i);
    printf("t73:%d\n", sum);
    return 0;
}
