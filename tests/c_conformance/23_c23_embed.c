// 23_c23_embed.c — ISO C23 `-std=c23` `#embed` binary inclusion
#include <stdio.h>

static const unsigned char embedded[] = {
#embed "inc/sample.bin"
};

int main(void) {
    // "CARVE!" = 67, 65, 82, 86, 69, 33
    int ok = (sizeof(embedded) == 6 && embedded[0] == 'C' && embedded[1] == 'A'
        && embedded[2] == 'R' && embedded[3] == 'V' && embedded[4] == 'E' && embedded[5] == '!');
    printf("embed:%d,%c%c%c%c%c%c\n", (int)sizeof(embedded),
        embedded[0], embedded[1], embedded[2], embedded[3], embedded[4], embedded[5]);
    return ok ? 0 : 1;
}
