#include <stdio.h>
int main(void) {
    unsigned char comp[201] = {0};
    int cnt = 0, last = 0;
    for (int i = 2; i <= 200; ++i) if (!comp[i]) {
        cnt++; last = i;
        for (int j = i * i; j <= 200; j += i) comp[j] = 1;
    }
    printf("t188:%d,%d\n", cnt, last);
    return 0;
}
