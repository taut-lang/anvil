# Carve ISO C (C89–C23) & ISO C++ (C++98–C++26) Conformance Matrix

This document tracks Carve's transparent, test-verified coverage of finalized ISO C and ISO C++ language proposals, built-in standard headers, `-std=` / `-f*` strict isolation gates, and remaining scope boundaries.

---

## 1. ISO C Standards (`carve -std=c89..c2y | gnu89..gnu2y`)

| Standard | Key Features & Gates | Status | Verification |
|---|---|---|---|
| **C89 / C90** (`-std=c89`, `-ansi`) | Strict ISO C89/90, rejects `//` comments, mixed decls, VLAs, designated initializers, compound literals under `-pedantic-errors` | **Complete** | `220/220` `c-testsuite`, `128/128` `c-torture`, negative gates |
| **C99** (`-std=c99`) | `//`, mixed decls, `for`-init decls, 1D/2D/N-D VLAs (`sizeof(vla)`), nested designated initializers, compound literals, flexible array members, `restrict`, `inline`, `_Bool`, `<stdint.h>`, `<stdbool.h>` | **Complete** | `c-testsuite`, `c-torture`, `zlib v1.3.1`, `lz4 v1.10.0`, `cJSON` |
| **C11 / C17 / C18** (`-std=c11/c17`) | `_Static_assert` (2-arg), `_Generic`, `_Alignas`/`_Alignof`, anonymous structs/unions, `_Noreturn`, `_Thread_local`, `_Atomic` + `<stdatomic.h>` native hardware atomics | **Complete** | `c-testsuite`, `c-torture`, `60/60` CFuzz, `rw01`–`rw03` |
| **C23 / C2y** (`-std=c23`) | `bool`/`true`/`false`/`nullptr`/`constexpr`/`typeof`/`typeof_unqual`/`static_assert` (1-arg), `[[...]]` attributes, `0b` binary literals, `'` digit separators, `__VA_OPT__`, `#embed`, `#elifdef`/`#elifndef`/`#warning`, `_BitInt(1..128)` + `__int128` (`libcarve_rt`), `<stdckdint.h>`, fixed-underlying-type enums | **Complete (Core)** | E2E `c23_*`, `c-torture`, negative `-std=c17` gates |
| **GNU & MSVC Dialects** | `-std=gnu*` (`__attribute__`, statement exprs, `?:` Elvis, case ranges, computed `goto`, `__builtin_*`), `-fms-extensions` (`__declspec`, `__stdcall`, `__int64`) — strictly rejected in ISO `-pedantic-errors` mode | **Complete (Core)** | E2E `41`–`45`, `c-torture`, Win64 PE-COFF CI |

---

## 2. ISO C++ Standards (`carve++ -std=c++98..c++26 | gnu++98..gnu++26`)

| Standard | Key Finalized Proposals Implemented | Strict Older-`-std=` Gate |
|---|---|---|
| **C++98 / C++03** | Classes, single/multiple/diamond virtual inheritance, Itanium `_Z` mangling/demangling, `_ZTV`/`_ZTI`/`_ZThn`, RAII LIFO dtors, templates, partial specialization, SFINAE, ADL, member pointers (`.*`/`->*`), RTTI (`typeid`/`dynamic_cast`), zero-cost Itanium EH (`try`/`catch`/`throw`/rethrow) | `-fno-exceptions`, `-fno-rtti` |
| **C++11 / C++14** | `auto`, lambdas (captures + generic), `nullptr`, `constexpr`, `noexcept`, `override`/`final`, `enum class`, rvalue refs (`T&&`), move semantics, delegating ctors, variadic templates, `= default`/`= delete`, range-`for`, `decltype`, `static_assert`, `__cxa_guard_*` thread-safe static locals, digit separators, binary literals | Rejected under `-std=c++98` (`dg120`+) |
| **C++17** | `if constexpr`, structured bindings (`auto [a, b]`), fold expressions, CTAD, nested namespaces (`namespace a::b::c`), `inline` variables, `if (init; cond)`, 1-arg `static_assert` | Rejected under `-std=c++14`/`c++11` |
| **C++20** | **Concepts & `requires`** (clauses, expressions, subsumption), **`operator<=>`** (explicit & `= default` + synthesis), **Stackless Coroutines** (`co_await`/`co_yield`/`co_return` frontend state machine), **Modules** (`export module`, partitions, `:private`, `.pcm` BMI), `consteval`/`constinit`, `constexpr new`/`delete`, structural NTTPs, designated initializers, `using enum`, range-`for` init-stmt, `char8_t` | Rejected under `-std=c++17` / `-fno-concepts` / `-fno-coroutines` / `-fno-modules` / `-fno-char8_t` |
| **C++23** | **P0847R7** Deducing `this`, **P1938R3** `if [!]consteval`, **P2128R6** multidimensional `operator[](i, j, ...)`, **P1169R4/P2589R1** `static operator()`/`[]`, **P0330R8** `uz`/`zu`/`z` literals, **P0849R8** `auto(x)`/`auto{x}`, **P1774R8** `[[assume(expr)]]` -> KIR `assume`, **P2334R1/P2437R1** `#elifdef`/`#elifndef`/`#warning`, **P0323R12** `<expected>`, **P0009R18** `<mdspan>`, **P2093R14** `<print>`, **P0429R9** `<flat_map>`, **P1222R4** `<flat_set>`, **P0448R4** `<spanstream>`, **P0881R7** `<stacktrace>` | Rejected under `-std=c++20` (`dg121`–`dg128`, `dg144`) |
| **C++26** | **P2900R14** Contracts (`pre`/`post`/`contract_assert` + `--verify-c` Z3 + `<contracts>`), **P2996R13** Static Reflection (`^^T`/`^^Enum`/`^^fn`, `[: r :]`, `std::meta::*`, `is_same_type`, `enumerators_of`, `extract`, `<meta>`) + **P1306R5** `template for`, **P3068R6** `constexpr` exceptions (`try`/`catch`/`throw`/rethrow in constant eval), **P2786R13** Trivial Relocation (`trivially_relocatable_if_eligible`, `replaceable_if_eligible`, `__is_trivially_relocatable`, `std::trivially_relocate`), **P2795R5** Erroneous behavior (`0xAA` deterministic auto-var init) & `[[indeterminate]]`, **P2662R3** Pack indexing (`Ts...[I]`, `args...[I]`), **P2169R4** Placeholder `_`, **P2573R2** `= delete("reason")`, **P2741R3** User-generated `static_assert` messages, **P2686R5** `constexpr` structured bindings, **P1061R10** Structured binding packs, **P2558R2** `@`/`$`/`` ` `` basic charset, **P2809R3** Trivial infinite loops, **P2300R10** `<execution>`, **P0843R14** `<inplace_vector>`, **P0447R28** `<hive>`, **P2546R5** `<debugging>` | Rejected under `-std=c++23` (`dg128`, `dg139`–`dg143`, `-fno-contracts`, `-fno-reflection`) |

---

## 3. Built-in C++ Core STL & ABI Headers (`53` Total)

- **C Compatibility & Core Runtime (`13`)**: `<cstddef>`, `<cstdint>`, `<climits>`, `<cfloat>`, `<cstdarg>`, `<cstdio>`, `<cstdlib>`, `<cstring>`, `<cassert>`, `<new>`, `<typeinfo>`, `<exception>`, `<cxxabi.h>`
- **Containers (`14`)**: `<array>`, `<vector>`, `<deque>`, `<list>`, `<set>`, `<map>`, `<unordered_map>`, `<flat_map>`, `<flat_set>`, `<queue>`, `<stack>`, `<bitset>`, `<inplace_vector>`, `<hive>`
- **Strings, Views, Streams & Formatting (`8`)**: `<string>`, `<string_view>`, `<span>`, `<mdspan>`, `<sstream>`, `<spanstream>`, `<format>`, `<print>`
- **Utilities, Metaprogramming & Algorithms (`10`)**: `<utility>`, `<type_traits>`, `<memory>`, `<optional>`, `<expected>`, `<tuple>`, `<variant>`, `<functional>`, `<algorithm>`, `<ranges>`
- **Numerics, Concurrency, Reflection & C++26 (`8`)**: `<cmath>`, `<bit>`, `<numbers>`, `<ratio>`, `<chrono>`, `<random>`, `<regex>`, `<compare>`, `<coroutine>`, `<atomic>`, `<mutex>`, `<thread>`, `<stdexcept>`, `<source_location>`, `<stacktrace>`, `<meta>`, `<execution>`, `<debugging>`, `<contracts>`

*(Plus 10 freestanding ISO C headers `<stddef.h>`..`<stdatomic.h>` and 15 hosted libc facades.)*

---

## 4. Transparent Scope Boundaries (Tracked in `ROADMAP.md`)

- Carve's built-in headers provide a self-contained, standard-gated C++98–C++26 core library verified by `144/144` `g++.dg` and `196/196` E2E tests.
- Full unmodified upstream `libc++` / `libstdc++` STL self-compilation, `sqlite3.c` amalgamation, and C++ exception SEH unwinding on Windows x86_64 (Windows currently supports full C++98–C++26 non-throwing execution + `-fno-exceptions` + `constexpr` exceptions) are tracked in [`ROADMAP.md`](ROADMAP.md).
