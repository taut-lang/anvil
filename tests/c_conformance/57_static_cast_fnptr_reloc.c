#include <stdio.h>
#include <stdint.h>

typedef long (*PyCFunction)(void *self, long arg);

static long my_add(void *self, long arg) { (void)self; return arg + 10; }
static long my_mul(void *self, long arg) { (void)self; return arg * 3; }

struct PyMethodDef {
    const char *ml_name;
    PyCFunction ml_meth;
    int ml_flags;
    const unsigned char *ml_doc;
};

static int g_arr[6] = { 10, 20, 30, 40, 50, 60 };
struct Holder { int a; int b; };
static struct Holder g_hold = { 7, 99 };

static struct PyMethodDef methods[] = {
    { "add", (PyCFunction)my_add, 1, (const unsigned char *)"adds ten" },
    { "mul", (PyCFunction)(void *)my_mul, 2, (const unsigned char *)"times three" },
    { (const char *)0, (PyCFunction)0, 0, (const unsigned char *)0 }
};

static void *ptrs[] = {
    (void *)&g_arr[3],
    (void *)&g_hold.b,
    (void *)(g_arr + 5)
};

int main(void) {
    long v = 5;
    for (int i = 0; methods[i].ml_meth; ++i) {
        v = methods[i].ml_meth((void *)0, v) + methods[i].ml_flags;
    }
    int a3 = *(int *)ptrs[0];
    int hb = *(int *)ptrs[1];
    int a5 = *(int *)ptrs[2];
    printf("reloc:%ld,%s,%s;%d,%d,%d\n", v, methods[0].ml_name, (const char *)methods[1].ml_doc, a3, hb, a5);
    return (v == 50 && a3 == 40 && hb == 99 && a5 == 60) ? 0 : 1;
}
