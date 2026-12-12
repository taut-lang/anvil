// 02_cxx20_raw_str_casts.cpp — C++20 raw strings, static_cast, using alias, binary/digit-sep, enum class
#include <cstdio>
#include <cstring>

using u32 = unsigned int;

enum class Status : unsigned char {
    Ok = 0,
    Warn = 1,
    Err = 2
};

static_assert(sizeof(Status) == 1);

int main() {
    const char *raw = R"delim(a\nb"c)delim";
    double pi_approx = 3.75;
    int truncated = static_cast<int>(pi_approx); // 3
    u32 mask = 0b1111'0000U; // 240
    Status st = Status::Ok;
    printf("cxx_raw:%s,%d,%u,%d\n", raw, truncated, mask, (int)st);
    return (strcmp(raw, "a\\nb\"c") == 0 && truncated == 3 && mask == 240U && st == Status::Ok) ? 0 : 1;
}
