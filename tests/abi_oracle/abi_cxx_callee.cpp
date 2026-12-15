#include "abi_cxx_interop.hpp"

extern "C" TrivialDefaultDtor cxx_echo_trivial_dtor(TrivialDefaultDtor t) {
    TrivialDefaultDtor r;
    r.x = t.x + 10;
    r.y = t.y + 20;
    return r;
}

extern "C" int cxx_check_nt_byval(NonTrivialByVal v) {
    int id_ok = (v.self == &v.x) ? 1 : 0;
    return id_ok * 1000 + v.x;
}

extern "C" int cxx_check_implicit_nt_wrap(ImplicitNtWrap w) {
    int id_ok = (w.inner.self == &w.inner.x) ? 1 : 0;
    return id_ok * 10000 + w.tag * 100 + w.inner.x;
}
