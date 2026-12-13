// anvil-dg: exec-unix std=c++20 diff=1 expect=dg39:142,210,999
#include <stdio.h>
struct EBase { int v; EBase(int x) : v(x) {} virtual ~EBase() {} };
struct EDer : EBase { EDer(int x) : EBase(x) {} };
int run_case(int k) {
    try {
        if (k == 1) throw 42;
        if (k == 2) throw EDer(10);
        throw 1.5;
    } catch (int x) { return 100 + x; }
      catch (const EBase& e) { return 200 + e.v; }
      catch (...) { return 999; }
}
int main(void) {
    printf("dg39:%d,%d,%d\n", run_case(1), run_case(2), run_case(3));
    return 0;
}
