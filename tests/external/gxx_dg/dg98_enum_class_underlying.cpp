// anvil-dg: exec std=c++20 diff=1 expect=dg98:1,2,200
#include <stdint.h>
#include <stdio.h>
enum class Code : uint16_t { Ok = 0, Warn = 100, Err = 200 };
int main() {
    Code c = Code::Err;
    printf("dg98:%d,%d,%d\n", (int)(c == Code::Err), (int)sizeof(Code), (int)c);
    return 0;
}
