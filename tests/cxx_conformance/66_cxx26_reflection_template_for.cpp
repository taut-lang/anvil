#include <stdio.h>
#include <meta>

struct SensorCfg {
    int id;
    int rate;
    int gain;
};

int double_val(int x) { return x * 2; }

static_assert(std::meta::size_of(^^SensorCfg) == sizeof(SensorCfg));
static_assert(std::meta::member_count(^^SensorCfg) == 3);
static_assert(std::meta::is_class_type(^^SensorCfg));
static_assert(std::meta::is_integral_type(^^int));

int main(void) {
    [: ^^int :] spliced_num = 77;
    SensorCfg cfg{5, 100, 3};
    int sum = 0;
    printf("refl:%s,%d,", std::meta::identifier_of(^^SensorCfg), spliced_num);
    template for (constexpr auto m : std::meta::nonstatic_data_members_of(^^SensorCfg)) {
        printf("%s=%d;", std::meta::identifier_of(m), cfg.[: m :]);
        sum += cfg.[: m :];
    }
    int (*fp)(int) = [: ^^double_val :];
    printf("sum=%d,fn=%d\n", sum, fp(21));
    return 0;
}
