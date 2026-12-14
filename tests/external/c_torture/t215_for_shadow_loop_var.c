#include <stdio.h>
int main(void) {
    int i = 99, sum = 0;
    for (int i = 0; i < 5; ++i) {
        int j = i * 2;
        sum += j;
    }
    printf("t215:%d,%d\n", i, sum);
    return 0;
}
