#include <stdio.h>
int main(void) {
    static const void *jt[] = { &&op_add, &&op_mul, &&op_sub, &&op_halt };
    int code[] = { 0, 5, 1, 3, 2, 4, 0, 10, 3 };
    int ip = 0, acc = 2;
    goto *jt[code[ip++]];
op_add: acc += code[ip++]; goto *jt[code[ip++]];
op_mul: acc *= code[ip++]; goto *jt[code[ip++]];
op_sub: acc -= code[ip++]; goto *jt[code[ip++]];
op_halt:
    printf("t22:%d\n", acc);
    return (acc == 27) ? 0 : 1;
}
