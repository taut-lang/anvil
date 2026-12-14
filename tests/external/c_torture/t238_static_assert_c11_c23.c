#include <stdio.h>
#include <stdint.h>
_Static_assert(sizeof(int32_t) == 4, "int32 must be 4 bytes");
_Static_assert(sizeof(int64_t) == 8, "int64 must be 8 bytes");
int main(void) {
    _Static_assert(_Alignof(int64_t) >= 4, "align check");
    printf("t238:ok\n");
    return 0;
}
