// 19_flag_short_enums.c — `-fshort-enums` packs enum sizes to smallest fitting integer width
#include <stdio.h>

enum Tiny { T_A = 0, T_B = 10 };
enum Medium { M_A = 0, M_B = 1000 };
enum Big { B_A = 0, B_B = 100000 };

_Static_assert(sizeof(enum Tiny) == 1, "Tiny must be 1 byte under -fshort-enums");
_Static_assert(sizeof(enum Medium) == 2, "Medium must be 2 bytes under -fshort-enums");
_Static_assert(sizeof(enum Big) == 4, "Big must be 4 bytes under -fshort-enums");

int main(void) {
    enum Tiny t = T_B;
    enum Medium m = M_B;
    enum Big b = B_B;
    printf("enums:%d,%d,%d\n", (int)sizeof(t), (int)sizeof(m), (int)sizeof(b));
    return (sizeof(t) == 1 && sizeof(m) == 2 && sizeof(b) == 4 && t == 10 && m == 1000 && b == 100000) ? 0 : 1;
}
