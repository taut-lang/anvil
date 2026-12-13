#include <stdio.h>
#include <string.h>
int main(void) {
    const char* s = "hello" ", " "world\x21";
    const char* oct = "\101\102\103";
    printf("t114:%s,%s,%d\n", s, oct, (int)strlen(s));
    return 0;
}
