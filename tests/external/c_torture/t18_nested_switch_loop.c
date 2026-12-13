#include <stdio.h>
int main(void) {
    int acc = 0;
    for (int i = 0; i < 12; ++i) {
        switch (i % 4) {
            case 0: acc += 1; break;
            case 1:
                switch (i / 4) {
                    case 0: acc += 10; break;
                    case 1: acc += 20; continue;
                    default: acc += 30; break;
                }
                acc += 2;
                break;
            case 2: acc += 100; /* fallthrough */
            default: acc += 5; break;
        }
    }
    printf("t18:%d\n", acc);
    return (acc == 397) ? 0 : 1;
}
