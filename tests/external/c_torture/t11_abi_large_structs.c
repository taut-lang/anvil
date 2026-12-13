#include <stdio.h>
struct Big { long long v[8]; };
static struct Big add_big(struct Big a, struct Big b) {
    struct Big r;
    for (int i = 0; i < 8; ++i) r.v[i] = a.v[i] + b.v[i] * (i + 1);
    return r;
}
int main(void) {
    struct Big a = {{1,2,3,4,5,6,7,8}};
    struct Big b = {{10,20,30,40,50,60,70,80}};
    struct Big c = add_big(a, b);
    long long s = 0;
    for (int i = 0; i < 8; ++i) s += c.v[i];
    printf("t11:%lld,%lld,%lld\n", c.v[0], c.v[7], s);
    return (c.v[0] == 11 && c.v[7] == 648 && s == 2076) ? 0 : 1;
}
