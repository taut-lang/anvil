# Upstream LLVM `libc++` Compatibility Matrix (`-stdlib=libc++ -std=c++20`)

Measured against **unmodified upstream LLVM 23.1.7 `libc++` headers** (`/opt/homebrew/opt/llvm/include/c++/v1`, `_LIBCPP_VERSION 230107`) on macOS ARM64 with zero header edits (`./carve++ -stdlib=libc++ -std=c++20`).
Carve's fast built-in freestanding/STL headers remain the default (`-stdlib=carve`); `-stdlib=libc++` automatically discovers host `libc++` `c++/v1` include paths and enables GCC/Clang compatibility builtins (`__has_builtin`, `__has_include_next`, `__has_feature`, `__has_attribute`, `_Pragma`, `__is_*` traits, `__remove_*`/`__make_*`/`__decay` type transforms, `__builtin_<math>`, `__atomic_*`, `inline namespace __1`, ISO C++ `[temp.inst]/2` lazy class-template member checking/lowering, nested template-id partial specialization matching, Itanium `St` standard substitution, and §5.2.3 key-function vtable/RTTI suppression).

## Summary

| Category | Pass | Total | Rate |
|---|---:|---:|---:|
| Tracked M10 unmodified upstream LLVM 23.1.7 `libc++` headers (`-fsyntax-only`) | **31** | 31 | **100.0%** |
| Additional core + extended unmodified upstream LLVM 23.1.7 `libc++` headers (`<cmath>`, `<ratio>`, `<exception>`, `<stdexcept>`, `<typeinfo>`, `<typeindex>`, `<deque>`, `<forward_list>`, `<queue>`, `<stack>`, `<unordered_map>`, `<unordered_set>`) | **12** | 12 | **100.0%** |
| **Total unmodified upstream LLVM 23.1.7 `libc++` headers passing (`0` errors)** | **43** | — | — |
| Native runtime E2E (`libcxx_upstream_smoke.cpp`: 15 headers, bit-exact vs `clang++ -O2`) | **15** | 15 | **100.0%** |
| Native runtime E2E (`libcxx_upstream_full_smoke.cpp`: all 33 core headers in one TU, bit-exact vs `clang++ -O2`) | **33** | 33 | **100.0%** |
| Built-in Carve STL headers (default `-stdlib=carve`) | **53** | 53 | **100.0%** |

## Per-Header Status (31 Tracked M10 + 2 Core Math/Ratio Upstream LLVM 23.1.7 `libc++` Headers)

| Header | Syntax + Sema (`-std=c++20`) | Native Runtime Verified vs `clang++` | Notes |
|---|---|---|---|
| `<cstddef>` | **PASS** | Yes (`std::size_t`, `std::byte`) | Clean (0 errors) |
| `<cstdint>` | **PASS** | Yes (`std::uint8_t`, `std::uint64_t`) | Clean (0 errors) |
| `<climits>` | **PASS** | Yes | Clean (0 errors) |
| `<cfloat>` | **PASS** | Yes (included in 33-header TU) | Clean (0 errors) |
| `<cstdarg>` | **PASS** | Yes (included in 33-header TU) | Clean (0 errors) |
| `<cassert>` | **PASS** | Yes | Clean (0 errors) |
| `<cstring>` | **PASS** | Yes (`std::memset`, `std::memcpy`, `std::strlen`) | Clean (0 errors) |
| `<cstdio>` | **PASS** | Yes (`std::printf`) | Clean (0 errors) |
| `<cstdlib>` | **PASS** | Yes (`std::div`, `std::div_t`) | Clean (0 errors) |
| `<new>` | **PASS** | Yes (Itanium §5.2.3 key-fn + `St` mangling) | Clean (0 errors) |
| `<initializer_list>` | **PASS** | Yes (`sum_init({2, 4, 6, 8, 10}) == 30`) | Clean (0 errors) |
| `<limits>` | **PASS** | Yes (`numeric_limits<int>::max()/digits/is_signed`, `uint8_t::max()`) | Clean (0 errors; `__builtin_popcountg` constexpr folded) |
| `<type_traits>` | **PASS** | Yes (`is_same_v`, `remove_cvref_t`, `is_integral_v`, `is_pointer_v`) | Clean (0 errors across 10k+ LOC of LLVM 23 TMP) |
| `<concepts>` | **PASS** | Yes (`std::integral`, `std::same_as`, constrained templates) | Clean (0 errors) |
| `<compare>` | **PASS** | Yes (`Point::operator<=>` default synthesis) | Clean (0 errors) |
| `<bit>` | **PASS** | Yes (`std::endian::native == std::endian::little`) | Clean (0 errors) |
| `<utility>` | **PASS** | Yes (`std::exchange`, `std::move`, `std::pair`) | Clean (0 errors) |
| `<variant>` | **PASS** | Yes (`std::variant_size_v<std::variant<int, double>> == 2`) | Clean (0 errors; nested pack partial spec) |
| `<optional>` | **PASS** | Yes (`std::optional<int>` default ctor + `has_value()`) | Clean (0 errors) |
| `<span>` | **PASS** | Yes (`std::span<int, 5>` ctor + `size()` + `operator[]`) | Clean (0 errors; dynamic-extent `span<T>` ctor tracked for follow-up) |
| `<numeric>` | **PASS** | Yes (`std::accumulate`, `std::inner_product`, `std::iota`, `std::midpoint`) | Clean (0 errors) |
| `<array>` | **PASS** | Yes (`std::array<int, 4>` aggregate init + `size()` + `operator[]` + `tuple_size_v`) | Clean (0 errors) |
| `<string_view>` | **PASS** | Yes (`std::basic_string_view<char>` ctor + `size()` + comma-lvalue `operator[]`) | Clean (0 errors) |
| `<tuple>` | **PASS** | Yes (`std::tuple_size_v<std::tuple<int, double, char>> == 3`) | Clean (0 errors; nested pack partial spec) |
| `<iterator>` | **PASS** | Yes (`std::iterator_traits<int*>::value_type`) | Clean (0 errors) |
| `<memory>` | **PASS** | Yes (`std::addressof`) | Clean (0 errors) |
| `<string>` | **PASS** | Included in 33-header TU | Clean (0 errors); heap-allocating `std::string` runtime methods tracked for follow-up |
| `<vector>` | **PASS** | Included in 33-header TU | Clean (0 errors); heap-allocating `std::vector` runtime methods tracked for follow-up |
| `<functional>` | **PASS** | Yes (`std::plus<int>`, `std::multiplies<int>`) | Clean (0 errors) |
| `<algorithm>` | **PASS** | Yes (`std::min`, `std::max`, `std::clamp` with transparent `__less<>`) | Clean (0 errors) |
| `<ranges>` | **PASS** | Included in 33-header TU | Clean (0 errors); full view-adaptor pipeline runtime execution tracked for follow-up |
| `<cmath>` *(extra)* | **PASS** | Yes (`std::sqrt`, `std::pow`, `std::floor`, `std::copysign`) | Clean (0 errors; 120+ `__builtin_<math>` builtins) |
| `<ratio>` *(extra)* | **PASS** | Yes (`std::ratio<2, 6>::num == 1`, `den == 3`) | Clean (0 errors; 64-bit integer variable-template folding) |

*(Additional 10 extended upstream LLVM 23.1.7 headers verified clean with `0` errors under `-stdlib=libc++ -std=c++20 -fsyntax-only`: `<exception>`, `<stdexcept>`, `<typeinfo>`, `<typeindex>`, `<deque>`, `<forward_list>`, `<queue>`, `<stack>`, `<unordered_map>`, `<unordered_set>`.)*

## Runtime Reproduction

```bash
# 1. 15-header upstream libc++ runtime smoke (bit-exact vs `clang++ -stdlib=libc++ -std=c++20 -O2`)
./carve++ -stdlib=libc++ -std=c++20 -O2 tests/cxx_conformance/libcxx_upstream_smoke.cpp -o /tmp/libcxx_smoke
/tmp/libcxx_smoke
# libcxx:1,1,1,0|1,1,42|2147483647,255,1,31|1|1,1|10,99,25|30|9,2,6

# 2. Full 33-header upstream libc++ single-TU runtime smoke (bit-exact vs `clang++ -stdlib=libc++ -std=c++20 -O2`)
./carve++ -stdlib=libc++ -std=c++20 -O2 tests/cxx_conformance/libcxx_upstream_full_smoke.cpp -o /tmp/libcxx_full33
/tmp/libcxx_full33
# libcxx33:1/3|5,32,3,-4|100|30,30,23,15|3,7,10|77|43|5,2,10|5,c,e|0,3,2,1
```
