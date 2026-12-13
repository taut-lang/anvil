#include <stdio.h>

constexpr const char* ok_reason(void) {
    return "size must match int";
}

static_assert(sizeof(int) == 4, ok_reason());

struct Api {
    static int compute(int x) { return x + 10; }
    static void legacy(int) = delete("use Api::compute instead");
};

int main(void) {
    printf("c26diag:%d\n", Api::compute(32));
    return 0;
}
