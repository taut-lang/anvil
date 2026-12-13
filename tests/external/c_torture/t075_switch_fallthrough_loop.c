#include <stdio.h>
static int run_ft(int n) {
    int acc = 0;
    for (int i = 0; i < n; i++) {
        switch (i % 5) {
            case 0: acc += 1;
            case 1: acc += 2; break;
            case 2: acc += 4;
            case 3: acc += 8;
            default: acc += 16; break;
        }
    }
    return acc;
}
int main(void) {
    printf("t75:%d\n", run_ft(17));
    return 0;
}
