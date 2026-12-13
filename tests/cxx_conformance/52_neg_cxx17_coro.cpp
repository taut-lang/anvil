struct Stub {
    struct promise_type {};
};
Stub bad_coro() {
    co_return;
}
