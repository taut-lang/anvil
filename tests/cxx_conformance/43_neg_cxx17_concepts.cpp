template<typename T>
concept IntegralOnly = sizeof(T) >= 1;

template<IntegralOnly T>
T id(T x) { return x; }

int main() { return id(1); }
