#include <stdio.h>
static void my_cpy(char *d, const char *s) { while ((*d++ = *s++) != '\0') {} }
int main(void) {
    char buf[32];
    my_cpy(buf, "carve_torture_231");
    printf("t231:%s\n", buf);
    return 0;
}
