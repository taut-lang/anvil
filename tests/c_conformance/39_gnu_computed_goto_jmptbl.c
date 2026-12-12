#include <stdio.h>

static int run_vm(const int *code, int n) {
    static void *jt[] = { &&OP_ADD, &&OP_MUL, &&OP_SUB, &&OP_HALT };
    int acc = 10;
    int pc = 0;
    if (n <= 0) return acc;
    goto *jt[code[pc]];
OP_ADD:
    acc += code[pc + 1];
    pc += 2;
    goto *jt[code[pc]];
OP_MUL:
    acc *= code[pc + 1];
    pc += 2;
    goto *jt[code[pc]];
OP_SUB:
    acc -= code[pc + 1];
    pc += 2;
    goto *jt[code[pc]];
OP_HALT:
    return acc;
}

int main(void) {
    int prog[] = { 0, 5, 1, 4, 2, 18, 3 };
    void *direct = &&DONE;
    int x = 1;
    goto *direct;
    x = 999;
DONE:
    printf("cgoto:%d,%d\n", run_vm(prog, 7), x);
    return 0;
}
