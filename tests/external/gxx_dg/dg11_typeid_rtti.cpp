// anvil-dg: exec std=c++17 diff=1 expect=dg11:1,0
#include <stdio.h>
#include <typeinfo>
struct Base { virtual ~Base() {} };
struct Sub : Base {};
int main(void) {
    Sub s;
    Base* p = &s;
    int same = (typeid(*p) == typeid(Sub)) ? 1 : 0;
    int diff = (typeid(*p) == typeid(Base)) ? 1 : 0;
    printf("dg11:%d,%d\n", same, diff);
    return 0;
}
