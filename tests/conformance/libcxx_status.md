# Upstream LLVM `libc++` Compatibility Matrix (`-stdlib=libc++ -std=c++20`)

Measured against **unmodified upstream LLVM 21.1 `libc++` headers** (`/opt/homebrew/opt/llvm/include/c++/v1`) on macOS ARM64 with zero header edits (`./carve++ -stdlib=libc++ -std=c++20`).
Carve's fast built-in freestanding/STL headers remain the default (`-stdlib=carve`); `-stdlib=libc++` automatically discovers host `libc++` `c++/v1` include paths and enables GCC/Clang compatibility builtins (`__has_builtin`, `__has_include_next`, `__has_feature`, `__has_attribute`, `_Pragma`, `__is_*` traits, `__remove_*`/`__make_*`/`__decay` type transforms, `inline namespace __1`, Itanium `St` standard substitution, and §5.2.3 key-function vtable/RTTI suppression).

## Summary

| Category | Pass | Total | Rate |
|---|---:|---:|---:|
| Unmodified upstream LLVM 21 `libc++` headers (`-fsyntax-only`) | **17** | 31 | **54.8%** |
| Unmodified upstream LLVM 21 `libc++` runtime E2E (`libcxx_upstream_smoke.cpp`, bit-exact vs `clang++ -O2`) | **15** | 15 | **100.0%** |
| Built-in Carve STL headers (default `-stdlib=carve`) | **38** | 38 | **100.0%** |

## Per-Header Status (31 Probed Upstream LLVM 21 `libc++` Headers)

| Header | Syntax + Sema (`-std=c++20`) | Native Runtime Verified vs `clang++` | Remaining Blocker / Notes |
|---|---|---|---|
| `<cstddef>` | **PASS** | Yes (`std::size_t`, `std::byte`) | Clean (0 errors) |
| `<cstdint>` | **PASS** | Yes (`std::uint8_t`, `std::uint64_t`) | Clean (0 errors) |
| `<climits>` | **PASS** | Yes | Clean (0 errors) |
| `<cfloat>` | **PASS** | — | Clean (0 errors) |
| `<cstdarg>` | **PASS** | — | Clean (0 errors) |
| `<cassert>` | **PASS** | Yes | Clean (0 errors) |
| `<cstring>` | **PASS** | Yes (`std::memset`, `std::memcpy`, `std::strlen`) | Clean (0 errors) |
| `<cstdio>` | **PASS** | Yes (`std::printf`) | Clean (0 errors) |
| `<cstdlib>` | **PASS** | Yes (`std::div`, `std::div_t`) | Clean (0 errors) |
| `<new>` | **PASS** | Yes (Itanium §5.2.3 key-fn + `St` mangling) | Clean (0 errors) |
| `<initializer_list>` | **PASS** | Yes (`sum_init({2, 4, 6, 8, 10}) == 30`) | Clean (0 errors) |
| `<limits>` | **PASS** | Yes (`numeric_limits<int>::max()/digits/is_signed`, `uint8_t::max()`) | Clean (0 errors; `__builtin_popcountg` constexpr folded) |
| `<type_traits>` | **PASS** | Yes (`is_same_v`, `remove_cvref_t`, `is_integral_v`, `is_pointer_v`) | Clean (0 errors across 10k+ LOC of LLVM 21 TMP) |
| `<concepts>` | **PASS** | Yes (`std::integral`, `std::same_as`, constrained templates) | Clean (0 errors) |
| `<compare>` | **PASS** | Yes (`Point::operator<=>` default synthesis) | Clean (0 errors) |
| `<bit>` | **PASS** | Yes (`std::endian::native == std::endian::little`) | Clean (0 errors) |
| `<utility>` | **PASS** | Yes (`std::exchange`, `std::move`, `std::pair`) | Clean (0 errors); note 2-arg member-template ctor overload resolution tracked for M10 |
| `<variant>` | **XFAIL** (46 errs) | — | `variant:553` dependent template-member pointer syntax (`__dispatcher<_Is...>::template __dispatch<...>`) |
| `<optional>` | **XFAIL** (76 errs) | — | `optional:367` nested aggregate braced init of inline constexpr tag (`nullopt{...}`) |
| `<span>` | **XFAIL** (391 errs) | — | `__ranges/access.h:45` `_LIBCPP_AUTO_CAST` / `auto(expr)` inside `requires` compound requirements |
| `<numeric>` | **XFAIL** (395 errs) | — | Same `__ranges/access.h:45` dependency |
| `<array>` | **XFAIL** (408 errs) | — | `__algorithm/fill_n.h:45` complex attributed parameter/declarator + `__ranges` |
| `<string_view>` | **XFAIL** (415 errs) | — | Same `__ranges/access.h:45` dependency |
| `<tuple>` | **XFAIL** (538 errs) | — | `tuple:492` conditional `noexcept(...)` + pack expansion in deduction/ctor declarations |
| `<iterator>` | **XFAIL** (714 errs) | — | `__iterator/advance.h:70` `typename` functional-cast expressions (`typename iterator_traits<I>::difference_type(n)`) |
| `<memory>` | **XFAIL** (1,241 errs) | — | Depends on `<tuple>` + allocator traits dependent template syntax |
| `<string>` | **XFAIL** (1,287 errs) | — | Depends on `<string_view>`, `<memory>`, `__ranges/access.h` |
| `<vector>` | **XFAIL** (1,298 errs) | — | Depends on `<memory>`, `__algorithm/in_out_result.h`, `__ranges/access.h` |
| `<functional>` | **XFAIL** (1,787 errs) | — | `__functional/weak_result_type.h:61` member-function-pointer cv-ref qualified partial specializations (`_Rp (_Cp::*)(_A...) const &`) |
| `<algorithm>` | **XFAIL** (2,599 errs) | — | Depends on `<iterator>`, `<ranges>`, `<memory>`, `<tuple>` |
| `<ranges>` | **XFAIL** (2,941 errs) | — | Depends on `<iterator>`, `<tuple>`, `<functional>`, `__ranges/access.h` |

## Runtime Reproduction

```bash
./carve++ -stdlib=libc++ -std=c++20 -O2 tests/cxx_conformance/libcxx_upstream_smoke.cpp -o /tmp/libcxx_smoke
/tmp/libcxx_smoke
# Expected (bit-exact with `clang++ -stdlib=libc++ -std=c++20 -O2`):
# libcxx:1,1,1,0|1,1,42|2147483647,255,1,31|1|1,1|10,99,25|30|9,2,6
```
