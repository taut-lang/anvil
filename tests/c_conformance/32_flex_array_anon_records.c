#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

struct Packet {
    int kind;
    union {
        int ival;
        struct {
            short lo;
            short hi;
        };
    };
    int len;
    int data[];
};

int main(void) {
    int n = 5;
    struct Packet *p = (struct Packet *)malloc(sizeof(struct Packet) + (size_t)n * sizeof(int));
    p->kind = 3;
    p->lo = 12;
    p->hi = 34;
    p->len = n;
    int sum = 0;
    for (int i = 0; i < n; i++) {
        p->data[i] = (i + 1) * 10;
        sum += p->data[i];
    }
    int off_len = (int)offsetof(struct Packet, len);
    int off_data = (int)__builtin_offsetof(struct Packet, data);
    printf("fam:%d,%d,%d,%d,%d\n", p->kind, (int)p->lo, (int)p->hi, sum, off_data - off_len);
    free(p);
    return 0;
}
