// carve-dg: exec std=c++26 diff=0 expect=dg197:2
#include <stdio.h>
static int drops = 0;
struct Tok { ~Tok() { drops++; } };
int main() {
    {
        Tok _;
        Tok _;
    }
    printf("dg197:%d\n", drops);
    return 0;
}
