#include <stdio.h>
#include <stdint.h>
union UD { double d; uint64_t u; };
int main(void) {
    union UD x;
    x.d = 3.25;
    printf("t69:%016llx\n", (unsigned long long)x.u);
    return 0;
}
