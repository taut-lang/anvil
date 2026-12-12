#include <stdio.h>
#include <stdalign.h>

struct __attribute__((packed)) PackedRec {
    char a;
    int b;
    short c;
};

struct __attribute__((aligned(32))) AlignedRec {
    int x;
};

union __attribute__((transparent_union)) AnyArg {
    int i;
    long l;
};

static int __attribute__((visibility("hidden"))) hidden_fn(int v) {
    return v * 3;
}

static void __attribute__((noreturn)) abort_loop(void) {
    for (;;) {}
}

int main(void) {
    int __attribute__((unused)) ignored_var = 999;
    __typeof__(hidden_fn(4)) r = hidden_fn(4);
    if (r < 0) abort_loop();
    struct PackedRec pr = { 1, 200, 30 };
    printf("attr:%d,%d,%d,%d\n",
           (int)sizeof(struct PackedRec),
           (int)alignof(struct AlignedRec),
           pr.a + pr.b + pr.c,
           r);
    return 0;
}
