#include <stdio.h>
#include <stdint.h>
#pragma pack(push, 1)
struct Pkt { uint8_t tag; uint32_t id; uint16_t len; uint64_t ts; uint8_t crc; };
#pragma pack(pop)
int main(void) {
    struct Pkt p = { 0x5Au, 0x12345678u, 0x1337u, 0x0102030405060708ULL, 0xA5u };
    printf("t04:%zu,%u,%08x,%04x,%016llx,%u\n", sizeof(p), (unsigned)p.tag, p.id, (unsigned)p.len, (unsigned long long)p.ts, (unsigned)p.crc);
    return (sizeof(p) == 16 && p.id == 0x12345678u && p.ts == 0x0102030405060708ULL) ? 0 : 1;
}
