// carve-dg: compile-fail std=c++26 err=replaced by safe_op
struct Api { static void old_op(void) = delete("replaced by safe_op"); };
int main(void) { Api::old_op(); return 0; }
