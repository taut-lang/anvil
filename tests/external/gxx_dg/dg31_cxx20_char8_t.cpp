// anvil-dg: exec std=c++20 diff=1 expect=dg31:1,65,1
#include <stdio.h>
int main(void) {
    char8_t c = u8'A';
    const char8_t* s = u8"Hi";
    printf("dg31:%d,%d,%d\n", (int)sizeof(char8_t), (int)c, (int)(s[0] == u8'H'));
    return 0;
}
