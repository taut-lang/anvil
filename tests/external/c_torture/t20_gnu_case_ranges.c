#include <stdio.h>
static int bucket(int c) {
    switch (c) {
        case '0' ... '9': return 1;
        case 'a' ... 'f': return 2;
        case 'A' ... 'F': return 3;
        default: return 0;
    }
}
int main(void) {
    const char *s = "09afAFz!";
    int sum = 0;
    for (int i = 0; s[i]; ++i) sum = sum * 10 + bucket((unsigned char)s[i]);
    printf("t20:%d\n", sum);
    return (sum == 11223300) ? 0 : 1;
}
