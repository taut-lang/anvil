// 06_structs_bitfields_pack.c — Signed/unsigned bitfields, :0 reset, #pragma pack(push/pop/1), unions, flex arrays
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

struct Bits {
    int32_t s : 4;      // -8..7
    uint32_t u : 5;     // 0..31
    uint32_t : 0;       // align to next 4-byte unit!
    uint32_t next : 6;  // 0..63
};

#pragma pack(push, 1)
struct Packed1 {
    uint8_t a;
    uint32_t b;
    uint16_t c;
};
#pragma pack(pop)

struct Natural {
    uint8_t a;
    uint32_t b;
    uint16_t c;
};

struct Flex {
    uint32_t len;
    uint8_t data[];
};

_Static_assert(sizeof(struct Bits) == 8, "Bits size");
_Static_assert(sizeof(struct Packed1) == 7, "Packed1 size");
_Static_assert(offsetof(struct Packed1, b) == 1, "Packed1.b offset");
_Static_assert(sizeof(struct Natural) == 12, "Natural size");
_Static_assert(offsetof(struct Natural, b) == 4, "Natural.b offset");
_Static_assert(offsetof(struct Flex, data) == 4, "Flex.data offset");

int main(void) {
    struct Bits bf = { 0 };
    bf.s = -5;
    bf.u = 25;
    bf.next = 45;
    bf.s += 2; // -3
    struct Packed1 p = { 7, 0x11223344U, 900 };
    printf("bf:%d,%u,%u,pk=%u,%u\n", bf.s, bf.u, bf.next, (unsigned)p.a, (unsigned)p.c);
    return (bf.s == -3 && bf.u == 25 && bf.next == 45 && p.a == 7 && p.b == 0x11223344U && p.c == 900) ? 0 : 1;
}
