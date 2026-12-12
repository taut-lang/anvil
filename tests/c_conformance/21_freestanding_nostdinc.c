// 21_freestanding_nostdinc.c — `-ffreestanding -nostdinc`: ZERO host SDK, ZERO libc imports!
#if __STDC_HOSTED__ != 0
#error "expected __STDC_HOSTED__ == 0 under -ffreestanding"
#endif

static int fib(int n) {
    int a = 0;
    int b = 1;
    int i = 0;
    while (i < n) {
        int next = a + b;
        a = b;
        b = next;
        i = i + 1;
    }
    return a;
}

int main(void) {
    int f10 = fib(10); // 55
    return (f10 == 55) ? 0 : 1;
}
