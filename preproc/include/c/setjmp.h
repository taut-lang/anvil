#ifndef _CARVE_SETJMP_H
#define _CARVE_SETJMP_H
typedef long long jmp_buf[32];
int setjmp(jmp_buf env);
void longjmp(jmp_buf env, int val);
#endif
