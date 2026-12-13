template<typename... Ts>
struct Pick { using F = Ts...[0]; };
int main(void) { Pick<int>::F x = 1; return x; }
