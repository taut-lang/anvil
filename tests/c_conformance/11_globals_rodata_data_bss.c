// 11_globals_rodata_data_bss.c — .rodata, .data, .bss, global pointer relocations, local static
#include <stdio.h>
#include <string.h>

static const char RODATA_STR[] = "carve_rodata";
static int g_data_arr[4] = { 10, 20, 30, 40 };
static int g_bss_arr[4];
static int g_target = 55;
static int *g_ptr = &g_target;
static const char *g_msg = "hello_reloc";

static int inc_counter(void) {
    static int counter = 100;
    counter += 5;
    return counter;
}

static int f_double(int x) { return x * 2; }
static int f_triple(int x) { return x * 3; }
static int (*g_fn_table[2])(int) = { f_double, f_triple };

int main(void) {
    int c1 = inc_counter();
    int c2 = inc_counter();
    int bss_sum = g_bss_arr[0] + g_bss_arr[1] + g_bss_arr[2] + g_bss_arr[3];
    int data_sum = g_data_arr[0] + g_data_arr[1] + g_data_arr[2] + g_data_arr[3];
    int fn_res = g_fn_table[0](7) + g_fn_table[1](7); // 14 + 21 = 35
    printf("glob:%s,%s,%d,%d,%d,%d,%d\n", RODATA_STR, g_msg, bss_sum, data_sum, *g_ptr, c2, fn_res);
    if (strcmp(RODATA_STR, "carve_rodata") != 0) return 1;
    if (strcmp(g_msg, "hello_reloc") != 0) return 2;
    if (bss_sum != 0 || data_sum != 100 || *g_ptr != 55) return 3;
    if (c1 != 105 || c2 != 110 || fn_res != 35) return 4;
    return 0;
}
