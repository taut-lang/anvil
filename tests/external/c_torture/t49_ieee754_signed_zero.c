#include <stdio.h>
#include <stdint.h>
#include <string.h>
int main(void) {
    double pz = 0.0, nz = -0.0;
    int eq = (pz == nz) ? 1 : 0;
    uint64_t bp = 0, bn = 0;
    memcpy(&bp, &pz, 8);
    memcpy(&bn, &nz, 8);
    printf("t49:%d,%016llx,%016llx\n", eq, (unsigned long long)bp, (unsigned long long)bn);
    return (eq == 1 && bp == 0ULL && bn == 0x8000000000000000ULL) ? 0 : 1;
}
