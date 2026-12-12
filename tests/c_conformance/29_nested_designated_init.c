#include <stdio.h>

struct Inner {
    int vals[3];
    int tag;
};

struct Outer {
    int id;
    struct Inner sub[2];
    int tail[4];
};

static struct Outer g_out = {
    .sub[1].vals[2] = 77,
    .sub[0].tag = 5,
    .id = 11,
    .tail[2] = 99
};

static int g_mat[2][3] = {
    [1] = { [2] = 42, [0] = 7 },
    [0] = { [1] = 19 }
};

int main(void) {
    struct Outer loc = {
        .tail[3] = 88,
        .sub[1].vals[1] = 33,
        .sub[1].tag = 9,
        .id = 22
    };
    int lmat[2][3] = {
        [0] = { [2] = 13 },
        [1] = { [1] = 29 }
    };
    int g_zero = g_out.sub[0].vals[0] + g_out.sub[1].vals[0] + g_out.tail[0] + g_out.tail[3];
    int l_zero = loc.sub[0].tag + loc.sub[1].vals[0] + loc.tail[0] + loc.tail[2];
    printf("desig:%d,%d,%d,%d,%d;%d,%d,%d,%d,%d;%d,%d,%d,%d\n",
           g_out.id, g_out.sub[0].tag, g_out.sub[1].vals[2], g_out.tail[2], g_zero,
           loc.id, loc.sub[1].tag, loc.sub[1].vals[1], loc.tail[3], l_zero,
           g_mat[0][1], g_mat[1][0], g_mat[1][2], lmat[0][2] + lmat[1][1]);
    return 0;
}
