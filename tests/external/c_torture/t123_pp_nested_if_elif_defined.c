#include <stdio.h>
#define A 3
#define B 5
#if defined(A) && (A * B == 15) && !defined(UNDEF_SYM)
#  if (1 << 4) == 16
#    define RES 777
#  else
#    define RES 111
#  endif
#else
#  define RES 222
#endif
int main(void) {
    printf("t123:%d\n", RES);
    return 0;
}
