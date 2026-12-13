#include <stdio.h>
#include <stdint.h>
static uint16_t crc16(const unsigned char* data, int len) {
    uint16_t crc = 0xFFFFu;
    for (int i = 0; i < len; i++) {
        crc ^= (uint16_t)data[i] << 8;
        for (int b = 0; b < 8; b++)
            crc = (crc & 0x8000u) ? (uint16_t)((crc << 1) ^ 0x1021u) : (uint16_t)(crc << 1);
    }
    return crc;
}
int main(void) {
    const unsigned char msg[] = "123456789";
    printf("t127:%04x\n", (unsigned)crc16(msg, 9));
    return 0;
}
