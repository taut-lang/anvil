constexpr const char* custom_failure_msg(void) {
    return "custom C++26 assert failure";
}

static_assert(false, custom_failure_msg());

int main(void) { return 0; }
