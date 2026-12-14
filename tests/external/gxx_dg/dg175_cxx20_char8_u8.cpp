// carve-dg: exec std=c++20 diff=1 expect=dg175:1,65,66
#include <stdio.h>
int main() {
    const char8_t* s = u8"AB";
    printf("dg175:%zu,%d,%d\n", sizeof(char8_t), (int)s[0], (int)s[1]);
    return 0;
}
