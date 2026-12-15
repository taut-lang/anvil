// std-parity: lang=c std=c11 diff=1
#include <stdio.h>
#include <stdalign.h>
#include <stdatomic.h>
#define KIND(x) _Generic((x), default: 0, int: 1, double: 2, int*: 3, const int*: 4, char*: 5)
struct Aligned { alignas(16) int v; };
int main(void) {
    const int ci = 5;
    int arr[4] = {1,2,3,4};
    const int *cip = &ci;
    char s[3] = "hi";
    _Atomic int a = 10;
    int r1 = a++;
    int r2 = ++a;
    int r3 = (a += 5);
    int r4 = (a -= 3);
    int exp = 14;
    int ok1 = atomic_compare_exchange_strong(&a, &exp, 99);
    int exp2 = 50;
    int ok2 = atomic_compare_exchange_strong(&a, &exp2, 77);
    printf("c11:%d,%d,%d,%d,%d,%d|%zu|%d,%d,%d,%d|%d,%d,%d,%d\n",
           KIND(ci), KIND(3.14), KIND(arr), KIND(cip), KIND(s), KIND(1LL),
           alignof(struct Aligned),
           r1, r2, r3, r4, ok1, ok2, exp2, (int)a);
    return 0;
}
