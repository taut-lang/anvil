#include <stdio.h>

static int g_rng[] = {
    [0 ... 2] = 5,
    [4 ... 6] = 10,
    [7] = 100
};

int main(void) {
    int loc[8] = {
        [1 ... 3] = 7,
        [5 ... 6] = 20
    };
    int gsum = 0;
    int lsum = 0;
    int i;
    for (i = 0; i < (int)(sizeof(g_rng) / sizeof(g_rng[0])); i++) {
        gsum += g_rng[i];
    }
    for (i = 0; i < 8; i++) {
        lsum += loc[i];
    }
    printf("rng:%d,%d,%d,%d,%d\n",
           (int)(sizeof(g_rng) / sizeof(g_rng[0])),
           g_rng[3], gsum, loc[0] + loc[4], lsum);
    return 0;
}
