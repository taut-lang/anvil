// 03_c11_generic_align.c — ISO C11 (-std=c11): _Generic, _Static_assert, _Alignof, _Alignas, anon struct/union
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#define TYPE_TAG(x) _Generic((x), \
    int: 1, \
    double: 2, \
    char *: 3, \
    default: 9)

struct Packet {
    int32_t tag;
    union {
        int32_t i_val;
        struct {
            uint16_t lo;
            uint16_t hi;
        };
    };
};

_Static_assert(sizeof(int32_t) == 4, "int32_t must be 4 bytes");
_Static_assert(_Alignof(int64_t) == 8, "int64_t alignment");
_Static_assert(offsetof(struct Packet, i_val) == 4, "anon union offset");

int main(void) {
    int iv = 5;
    double dv = 3.5;
    char buf[4] = "abc";
    short sv = 1;
    int t1 = TYPE_TAG(iv);
    int t2 = TYPE_TAG(dv);
    int t3 = TYPE_TAG(buf);
    int t4 = TYPE_TAG(sv);

    struct Packet pk = { 0 };
    pk.tag = 7;
    pk.lo = 0x1234;
    pk.hi = 0x0001;
    int32_t combined = pk.i_val;
    printf("c11:%d,%d,%d,%d,%x\n", t1, t2, t3, t4, combined);
    return (t1 == 1 && t2 == 2 && t3 == 3 && t4 == 9 && combined == 0x00011234) ? 0 : 1;
}
