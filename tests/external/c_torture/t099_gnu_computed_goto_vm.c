#include <stdio.h>
static int run_vm(const int* code) {
    static void* tbl[] = { &&op_halt, &&op_add, &&op_mul, &&op_sub };
    int acc = 1, pc = 0;
    goto *tbl[code[pc]];
op_add: acc += code[pc + 1]; pc += 2; goto *tbl[code[pc]];
op_mul: acc *= code[pc + 1]; pc += 2; goto *tbl[code[pc]];
op_sub: acc -= code[pc + 1]; pc += 2; goto *tbl[code[pc]];
op_halt: return acc;
}
int main(void) {
    int prog[] = { 1, 9, 2, 4, 3, 5, 1, 7, 0 };
    printf("t99:%d\n", run_vm(prog));
    return 0;
}
