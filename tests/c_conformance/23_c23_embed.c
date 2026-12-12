// 23_c23_embed.c — ISO C23 `-std=c23` `#embed` binary inclusion
#include <stdio.h>

static const unsigned char embedded[] = {
#embed "inc/sample.bin"
};

int main(void) {
    // "ANVIL!" = 65, 78, 86, 73, 76, 33
    int ok = (sizeof(embedded) == 6 && embedded[0] == 'A' && embedded[1] == 'N'
        && embedded[2] == 'V' && embedded[3] == 'I' && embedded[4] == 'L' && embedded[5] == '!');
    printf("embed:%d,%c%c%c%c%c%c\n", (int)sizeof(embedded),
        embedded[0], embedded[1], embedded[2], embedded[3], embedded[4], embedded[5]);
    return ok ? 0 : 1;
}
