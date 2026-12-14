#include <stdio.h>
int main(void) {
    static const int prog[] = { 0, 5, 0, 7, 1, 0, 3, 2, 3 };
    void *jt[] = { &&op_push, &&op_add, &&op_mul, &&op_halt };
    int stk[16], sp = 0, pc = 0;
    goto *jt[prog[pc++]];
op_push: stk[sp++] = prog[pc++]; goto *jt[prog[pc++]];
op_add: stk[sp-2] += stk[sp-1]; sp--; goto *jt[prog[pc++]];
op_mul: stk[sp-2] *= stk[sp-1]; sp--; goto *jt[prog[pc++]];
op_halt:
    printf("t153:%d,%d\n", sp, stk[0]);
    return 0;
}
