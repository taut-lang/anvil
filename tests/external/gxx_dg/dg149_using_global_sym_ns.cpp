// carve-dg: exec std=c++20 diff=1 expect=dg149:35,12
#include <stdio.h>
static int raw_add(int a, int b) { return a + b; }
static int raw_mul(int a, int b) { return a * b; }
namespace api {
using ::raw_add;
using ::raw_mul;
}
int main() {
    printf("dg149:%d,%d\n", api::raw_add(15, 20), api::raw_mul(3, 4));
    return 0;
}
