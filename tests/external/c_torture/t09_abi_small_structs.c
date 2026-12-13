#include <stdio.h>
struct S1 { unsigned char a; };
struct S3 { unsigned char a, b, c; };
struct S5 { unsigned char a[5]; };
struct S7 { unsigned char a[7]; };
static struct S1 f1(struct S1 x) { x.a += 7; return x; }
static struct S3 f3(struct S3 x) { struct S3 r = { x.c, (unsigned char)(x.b + 1), x.a }; return r; }
static struct S5 f5(struct S5 x) { x.a[4] += x.a[0]; return x; }
static struct S7 f7(struct S7 x) { x.a[6] += x.a[1] + x.a[2]; return x; }
int main(void) {
    struct S1 r1 = f1((struct S1){10});
    struct S3 r3 = f3((struct S3){1, 2, 3});
    struct S5 r5 = f5((struct S5){{2, 3, 4, 5, 6}});
    struct S7 r7 = f7((struct S7){{1, 2, 3, 4, 5, 6, 7}});
    printf("t09:%u;%u,%u,%u;%u;%u\n", r1.a, r3.a, r3.b, r3.c, r5.a[4], r7.a[6]);
    return (r1.a == 17 && r3.a == 3 && r3.b == 3 && r5.a[4] == 8 && r7.a[6] == 12) ? 0 : 1;
}
