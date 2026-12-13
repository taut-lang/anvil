#include <stdio.h>
#define STR(x) #x
#define CAT(a, b) a ## b
#define CALL_ADD(fn, ...) fn(__VA_ARGS__)
static int add_3(int a, int b, int c) { return a + b + c; }
int main(void) {
    int CAT(my_, val) = CALL_ADD(add_3, 10, 20, 30);
    printf("t122:%s=%d\n", STR(hello_pp), my_val);
    return 0;
}
