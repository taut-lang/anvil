// 22_pragma_once_include.c — User `-I` header + `#pragma once` idempotence + `-D` / `-U` CLI macros
#include <stdio.h>
#include "helper.h"
#include "helper.h"

#ifdef REMOVED_MACRO
#error "REMOVED_MACRO should be undefined via -U"
#endif

#ifndef CLI_BONUS
#define CLI_BONUS 0
#endif

int main(void) {
    int r = helper_add(10, 20) + CLI_BONUS; // 153 + 7 = 160
    printf("inc:%d\n", r);
    return (r == 160) ? 0 : 1;
}
