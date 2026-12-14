#include <stdio.h>
int main(void) {
    int sum = 0;
    for (int i = 0; i < 10; ++i) {
        if (i % 2 == 0) continue;
        for (int j = 0; j < 10; ++j) {
            if (j == 3) continue;
            if (j == 7) break;
            sum += i * 10 + j;
        }
    }
    printf("t213:%d\n", sum);
    return 0;
}
