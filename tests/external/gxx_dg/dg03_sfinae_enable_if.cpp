// anvil-dg: exec std=c++17 diff=1 expect=dg03:10,20
#include <stdio.h>
#include <type_traits>
template<typename T, typename = typename std::enable_if<std::is_integral<T>::value>::type>
int classify(T) { return 10; }
template<typename T, typename = typename std::enable_if<!std::is_integral<T>::value>::type, typename = void>
int classify(T) { return 20; }
int main(void) {
    printf("dg03:%d,%d\n", classify(7), classify(3.5));
    return 0;
}
