#include <stdio.h>
#include <stdint.h>
struct __attribute__((packed)) Pkt { uint8_t tag; uint32_t val; uint16_t crc; uint8_t tail; };
int main(void) {
    struct Pkt p = { 0xAB, 0x12345678u, 0xCAFEu, 0x55 };
    printf("t96:%d,%x,%x,%x,%x\n", (int)sizeof(struct Pkt), p.tag, p.val, p.crc, p.tail);
    return 0;
}
