# Anvil Roadmap (M0–M7 North Star)

Anvil's long-term mission is to be a **formally verified, zero-LLVM, 100% Pure Taut + Kova** ISO C & ISO C++ compiler that:

1. **Implements ALL finalized ISO C (C89–C23/C2y) and ISO C++ (C++98–C++26) standards**, with **strict standard-version and feature-flag isolation** via one immutable `LangOptions` truth (so projects pinned to `-std=c89`, `-std=c11`, `-std=c++14`, `-std=c++17`, `-pedantic-errors`, `-fno-exceptions`, `-fno-rtti`, `-fno-concepts`, `-fno-coroutines`, `-fno-modules`, `-fno-contracts`, or `-fno-reflection` get deterministic, fail-closed rejection of disallowed newer features).
2. **Passes major public & upstream conformance suites** (`c-testsuite` 220/220 -> GCC `c-torture` & `g++.dg` -> upstream `libc++` test suite + unmodified `sqlite3.c`, `zlib`, `nlohmann/json`, `fmt`).
3. **Beats Clang/LLVM in BOTH compile speed AND runtime performance** (via Anvil TBAA / `restrict` / devirtualization / C++26 contracts-to-KIR hints + Kova Wave 14–16 loop nests, SLP vectorization, LTO, and PGO).
4. **Carries direct-production machine-checked formal verification** (`taut check --strict-overflow`, `taut modelcheck`, direct-production Lean 4 export from live compiler code with `0 sorry`, and Marmot-style source token-hash pinning).

---

## Completed Milestones (M0–M4)

| Milestone | Scope Delivered | Key Verification Metrics |
|---|---|---|
| **M0** | Canonical `LangOptions` (32 C/C++ standards + full CLI flag matrix), 8-phase preprocessor, verified LP64/LLP64/ILP32 layout & C-ABI classifier, Core ISO C89–C23 + C++20 entry, 4-platform CI | 33/33 E2E, 4/4 OSes green |
| **M1** | Nested designated initializers, compound literals, VLAs, C11 `<stdatomic.h>` native hardware atomics, `_Thread_local`, GNU & MSVC dialects, multi-TU linking, 3 real-world pure-C workloads (`rw01` DEFLATE, `rw02` JSON, `rw03` SHA-256/ChaCha20/Poly1305) | 64/64 E2E, 4/4 OSes green |
| **M2** | Core C++98–C++17 (classes, RAII LIFO dtors, single/multiple inheritance, `virtual`/`override`/`final`, templates/variadics/fold exprs, lambdas, range-for, structured bindings, Itanium `_ZTV`/`_ZTI`/`_ZThn` & zero-cost Kova LSDA exceptions), `rw04` C++17 ECS | 94/94 E2E, 4/4 OSes green |
| **M3** | Official `c-testsuite`, unmodified upstream MIT `cJSON` (3,512 LOC), 60-seed pure-Taut C fuzzer, diamond virtual inheritance, `__cxa_guard_*` static locals, Itanium §2.3 member pointers (`.*`/`->*`), SFINAE/partial-spec/ADL/`std::forward`, pre-opt `anvil --verify-c`, Anvil vs Clang benchmark harness, Marmot-style source pins | 106/106 E2E, `217/220` `c-testsuite`, `60/60` CFuzz |
| **M4 (Current)** | **Official `c-testsuite` `220/220` (`100.0%`)**; **Core C++20 & C++17 Depth** (`concept`, `requires`-clauses/exprs + subsumption, `operator<=>` explicit & `= default` + rewriting, `consteval`/`constinit`, `using enum`, C++20 designated initializers, range-for init-stmt, C++17 CTAD, nested namespaces, `inline` variables, strict `-std=` & `-fno-concepts` gates); **10 Built-in Core Mini-STL Headers** (`<compare>`, `<concepts>`, `<optional>`, `<string_view>`, `<span>`, `<array>`, `<memory>`, `<vector>`, `<algorithm>`, `<numeric>`) + `rw05` C++20 telemetry workload; **Direct-Production Lean 4 export** (`spec/anvil_spec.taut` -> 74/74 Lean 4 kernel certificates, zero detached mirrors!) + de-bloated universal `AnvilMetatheory.lean` (`54/54`, `0 sorry`, 128 total Lean 4 proofs) + 39 source pins | **`220/220` (`100%`) `c-testsuite`**, **120/120 E2E**, **128 Lean 4 proofs (`0 sorry`)**, **39/39 source pins** |

---

## Standard Library & Runtime Architecture (M5+)

- **Compiler Runtime (`libanvil_rt`)**: Anvil will build its own pure-Taut/C `libanvil_rt` (`compiler-rt` role: 128-bit integer ops, soft-float helpers, UBSan runtime traps, stack-probe helpers) alongside its built-in ISO freestanding headers.
- **Full C++20/23/26 Standard Library**: Anvil will parse and **self-compile upstream open-source `libc++` + `libc++abi` + `libunwind`** (Apache-2.0 with LLVM Exception — **zero LLVM compiler dependency!**) while remaining ABI-compatible with host `glibc` / `libSystem` / `UCRT` + `libstdc++` / host SDK headers, plus optional `musl` for fully self-contained static cross-compilation.

---

## Upcoming Milestones (M5–M7)

### M5 — Full C++20 Completion & Upstream `libc++` / Real C Projects
- **C++20 Language Completion**:
  - Stackless **Coroutines** (`co_await`, `co_yield`, `co_return`, promise frame transformation, HALO elision), strictly gated by `-std=c++20` & `-fcoroutines`/`-fno-coroutines`.
  - **C++20 Modules** (`export module`, `import`, BMI `.pcm` emission & module dependency scanning), strictly gated by `-std=c++20` & `-fmodules`/`-fno-modules`.
  - Full two-phase template lookup, non-type class template parameters, `constexpr` dynamic allocation, `char8_t`, `<ranges>` / `<format>` support.
- **Standard Library & External Workloads**:
  - Parse & self-compile core upstream `libc++` + `libc++abi` + `libunwind` modules (`libanvil_rt` runtime).
  - Compile unmodified upstream **`sqlite3.c`** (amalgamation), **`zlib`**, and **GCC `c-torture` execute suite** (`>= 95%` pass rate).

### M6 — ISO C++23 & C++26 Completion + Upstream `g++.dg` & `libc++` Suites
- **C++23**: Explicit object parameters ("deducing `this`"), `if consteval`, multidimensional `operator[]`, `auto(x)` decay copy, `std::expected` / `std::mdspan` / `std::print` via `libc++`, strictly gated on `-std=c++23`.
- **C++26**:
  - **Contracts** (`pre(...)`, `post(...)`, `contract_assert(...)`), strictly gated on `-std=c++26` & `-fcontracts`/`-fno-contracts` — AND lowered directly into verified Kova KIR assumption hints + `anvil --verify-c` obligations!
  - **Static Reflection** (`^^T`, `[:r:]`, `std::meta::*`), strictly gated on `-std=c++26` & `-freflection`/`-fno-reflection`.
  - Pack indexing `T...[I]`, placeholder `_`, trivial relocation.
- **Compliance**: Pass unmodified **`nlohmann/json`**, **`fmt`**, GCC **`g++.dg`** core suite, and upstream **`libc++`** test suite.

### M7 — Beating Clang/LLVM in Both Compile Speed & Runtime Performance + Full `--verify-c`
- **Anvil Frontend-to-Kova Optimization Hints**: Emit TBAA alias metadata, `restrict` / `noalias`, C++ devirtualization (`final` / LTO class hierarchy analysis), and C++26 contract assumptions into Kova KIR.
- **Kova Wave 14–16 Synergy**: Auto-vectorization (NEON / AVX2 / SVE SLP & loop vectorization), loop nest interchange/tiling, ThinLTO, and PGO — targeting **> 1.5x faster compile time AND >= 1.0x–1.2x faster runtime** than Clang/LLVM across compute, parsing, crypto, and C++ benchmarks.
- **`anvil --verify-c` Expansion**: Bounded arrays, loop invariant synthesis, pointer-provenance memory safety, and C++ `constexpr`/contract verification with independent Lean 4 / SMT certificates.
