// anvil-dg: exec std=c++20 diff=0 expect=dg67:1,1
#include <source_location>
#include <stdio.h>
int main() {
    auto loc = std::source_location::current();
    printf("dg67:%d,%d\n", (int)(loc.line() > 0), (int)(loc.file_name()[0] != 0));
    return 0;
}
