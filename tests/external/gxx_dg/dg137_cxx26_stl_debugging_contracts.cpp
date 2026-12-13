// carve-dg: exec std=c++26 diff=0 expect=dg137:0,1,0,x>0,1
#include <cstdio>
#include <debugging>
#include <contracts>

int main() {
    int dbg = std::is_debugger_present() ? 1 : 0;
    std::breakpoint_if_debugging();
    std::contracts::contract_violation cv(
        "x>0",
        std::contracts::assertion_kind::pre,
        std::contracts::evaluation_semantic::observe
    );
    std::contracts::invoke_default_contract_violation_handler(cv);
    int is_pre = (cv.kind() == std::contracts::assertion_kind::pre) ? 1 : 0;
    int is_term = cv.is_terminating() ? 1 : 0;
    int macro_ok = (__cpp_lib_debugging >= 202403L && __cpp_lib_contracts >= 202502L) ? 1 : 0;
    std::printf("dg137:%d,%d,%d,%s,%d\n", dbg, is_pre, is_term, cv.comment(), macro_ok);
    return 0;
}
