#include <stdio.h>
#include <stdint.h>
static uint64_t fnv1a(const char *s) {
    uint64_t h = 14695981039346656037ULL;
    while (*s) { h ^= (unsigned char)*s++; h *= 1099511628211ULL; }
    return h;
}
int main(void) {
    printf("t172:%016llx,%016llx\n",
           (unsigned long long)fnv1a("carve"),
           (unsigned long long)fnv1a("c-torture"));
    return 0;
}
