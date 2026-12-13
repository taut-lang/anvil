# Anvil Roadmap (M0–M7 North Star)

Anvil's long-term mission is to be a **formally verified, zero-LLVM, 100% Pure Taut + Kova** ISO C & ISO C++ compiler that:

1. **Implements ALL finalized ISO C (C89–C23/C2y) and ISO C++ (C++98–C++26) standards**, with **strict standard-version and feature-flag isolation** via one immutable `LangOptions` truth (so projects pinned to `-std=c89`, `-std=c11`, `-std=c++14`, `-std=c++17`, `-pedantic-errors`, `-fno-exceptions`, `-fno-rtti`, `-fno-concepts`, `-fno-coroutines`, `-fno-modules`, `-fno-contracts`, or `-fno-reflection` get deterministic, fail-closed rejection of disallowed newer features).
2. **Passes major public & upstream conformance suites** (`c-testsuite` 220/220 -> GCC `c-torture` & `g++.dg` -> upstream `libc++` test suite + unmodified `sqlite3.c`, `zlib`, `nlohmann/json`, `fmt`).
3. **Beats Clang/LLVM in BOTH compile speed AND runtime performance** (via Anvil TBAA / `restrict` / devirtualization / C++26 contracts-to-KIR hints + Kova Wave 14–16 loop nests, SLP vectorization, LTO, and PGO).
4. **Carries direct-production machine-checked formal verification** (`taut check --strict-overflow`, `taut modelcheck`, direct-production Lean 4 export from live compiler code with `0 sorry`, and Marmot-style source token-hash pinning).

---

## Completed Milestones (M0–M6)

| Milestone | Scope Delivered | Key Verification Metrics |
|---|---|---|
| **M0** | Canonical `LangOptions` (32 C/C++ standards + full CLI flag matrix), 8-phase preprocessor, verified LP64/LLP64/ILP32 layout & C-ABI classifier, Core ISO C89–C23 + C++20 entry, 4-platform CI | 33/33 E2E, 4/4 OSes green |
| **M1** | Nested designated initializers, compound literals, VLAs, C11 `<stdatomic.h>` native hardware atomics, `_Thread_local`, GNU & MSVC dialects, multi-TU linking, 3 real-world pure-C workloads (`rw01` DEFLATE, `rw02` JSON, `rw03` SHA-256/ChaCha20/Poly1305) | 64/64 E2E, 4/4 OSes green |
| **M2** | Core C++98–C++17 (classes, RAII LIFO dtors, single/multiple inheritance, `virtual`/`override`/`final`, templates/variadics/fold exprs, lambdas, range-for, structured bindings, Itanium `_ZTV`/`_ZTI`/`_ZThn` & zero-cost Kova LSDA exceptions), `rw04` C++17 ECS | 94/94 E2E, 4/4 OSes green |
| **M3** | Official `c-testsuite`, unmodified upstream MIT `cJSON` (3,512 LOC), 60-seed pure-Taut C fuzzer, diamond virtual inheritance, `__cxa_guard_*` static locals, Itanium §2.3 member pointers (`.*`/`->*`), SFINAE/partial-spec/ADL/`std::forward`, pre-opt `anvil --verify-c`, Anvil vs Clang benchmark harness, Marmot-style source pins | 106/106 E2E, `217/220` `c-testsuite`, `60/60` CFuzz |
| **M4** | Official `c-testsuite` `220/220` (`100.0%`); Core C++20 & C++17 Depth (`concept`, `requires`-clauses/exprs + subsumption, `operator<=>` explicit & `= default` + rewriting, `consteval`/`constinit`, `using enum`, C++20 designated initializers, range-for init-stmt, C++17 CTAD, nested namespaces, `inline` variables); 10 built-in Core Mini-STL headers + `rw05` C++20 telemetry workload; Direct-Production Lean 4 export (`spec/anvil_spec.taut`) + de-bloated universal `AnvilMetatheory.lean` | `220/220` `c-testsuite`, 120/120 E2E, 128 Lean 4 proofs (`0 sorry`), 39/39 source pins |
| **M5** | **C Industrial Completeness**: Spindle cast-wrapped static fn-ptr relocation fix, pure-Taut `libanvil_rt` + full `__int128`/`unsigned __int128`/C23 `_BitInt(1..128)`, unmodified upstream **`zlib v1.3.1`** (11 TUs, 7,073 LOC, bit-exact vs `cc -O2`), GCC **`c-torture`** execute suite (`64/64`); **ISO C++20 Completion**: frontend stackless coroutines (`<coroutine>`, `co_await`/`co_yield`/`co_return`, RAII cleanup), C++20 modules (`export module`, partitions, `module :private`, deterministic `.pcm` BMI, `--precompile`, `-fmodule-file=`), structural class NTTPs, `constexpr new`/`delete`, `char8_t`, NRVO + copy-on-return; **STL & Ecosystem**: 19 built-in STL headers (`<ranges>`, `<format>`, `<string>`, `<unordered_map>`, `<tuple>`, `<variant>`, `<functional>`, `<type_traits>` on `__is_*` compiler intrinsics, `libc++` idioms) + reusable Pure-Taut **`front.AnvilHeaderIndex`** (`CL-05`) | `220/220` `c-testsuite`, `64/64` `c-torture`, `140/140` E2E, `60/60` CFuzz, 148 Direct-Prod Lean 4 proofs (`0 sorry`), 46/46 source pins |
| **M6 (Current)** | **ISO C++23 Finalized Proposals** (strictly `-std=c++23` gated): deducing `this` (P0847R7), `if consteval`/`if !consteval` (P1938R3) + `constexpr <cmath>`, multidimensional `operator[](i,j)` (P2128R6) + `static operator()`/`[]` (P1169R4/P2589R1), `uz`/`zu`/`z` literals (P0330R8), `auto(x)`/`auto{x}` (P0849R8), `#elifdef`/`#elifndef`/`#warning`, `[[assume(expr)]]` (P1774R8 -> KIR `assume %tc`), `<expected>`/`<mdspan>`/`<print>`/`<flat_map>`/`<stacktrace>`/`std::unreachable()`; **ISO C++26 Finalized Proposals** (strictly `-std=c++26` gated): P2900R14 Contracts (`pre`/`post`/`contract_assert`, `-fcontract-semantic=ignore\|observe\|enforce\|quick_enforce` + `--verify-c` Z3 proof/refutation!), P2662R3 Pack Indexing (`Ts...[I]`, `args...[I]`), P2169R4 Placeholder `_`, P2741R3 user `static_assert` messages, P2573R2 `= delete("reason")`, P2686R5 `constexpr` structured bindings, P1061R10 structured binding packs, P2996R13 Static Reflection (`^^T`, `[:r:]`, `std::meta::*`) + P1306R5 `template for`, P2300R10 `<execution>` senders/receivers; **Core STL & Conformance**: `<stdexcept>`/`<map>`/`<atomic>`/`<mutex>`/`<thread>`/`<cmath>`, multi-try Itanium EH selector patching, GCC **`g++.dg`**-style suite (`64/64`), C++20 `nlohmann`/`fmt` stress test (`rw06`, `3.32x–3.49x` faster compile & `0.75x–0.93x` faster runtime than Clang 21.0!), and `bench_gemm -O3` beating Apple Clang 21.0 (`0.99x`) | **`220/220` `c-testsuite`**, **`64/64` `c-torture`**, **`64/64` `g++.dg`**, **`175/175` E2E**, **`60/60` CFuzz**, **174 Direct-Prod Lean 4 proofs (`0 sorry`)**, **54/54 source pins** |

---

## Standard Library & Runtime Architecture (M5+)

- **Compiler Runtime (`libanvil_rt`)**: Anvil will build its own pure-Taut/C `libanvil_rt` (`compiler-rt` role: 128-bit integer ops, soft-float helpers, UBSan runtime traps, stack-probe helpers) alongside its built-in ISO freestanding headers.
- **Full C++20/23/26 Standard Library**: Anvil will parse and **self-compile upstream open-source `libc++` + `libc++abi` + `libunwind`** (Apache-2.0 with LLVM Exception — **zero LLVM compiler dependency!**) while remaining ABI-compatible with host `glibc` / `libSystem` / `UCRT` + `libstdc++` / host SDK headers, plus optional `musl` for fully self-contained static cross-compilation.

---

## Upcoming Milestone (M7)

### M7 — Full Upstream `libc++` & `sqlite3.c` Self-Compilation + Beating Clang/LLVM Across the Board + Full `--verify-c`
- **Real Upstream C/C++ Self-Compilation**:
  - Parse and self-compile unmodified upstream Apache-2.0 **`libc++` + `libc++abi` + `libunwind`** modules alongside `libanvil_rt`.
  - Compile unmodified upstream **`sqlite3.c`** amalgamation (~250K LOC), unmodified **`nlohmann/json`**, and **`fmt`** headers.
- **Anvil Frontend-to-Kova Optimization Hints**: Emit TBAA alias metadata, `restrict` / `noalias`, C++ devirtualization (`final` / LTO class hierarchy analysis), and C++26 contract assumptions into Kova KIR.
- **Kova Wave 14–16 Synergy**: Auto-vectorization (NEON / AVX2 / SVE SLP & loop vectorization), loop nest interchange/tiling, ThinLTO, and PGO — targeting **> 1.5x faster compile time AND >= 1.0x–1.2x faster runtime** than Clang/LLVM across compute, parsing, crypto, and C++ benchmarks.
- **`anvil --verify-c` Expansion**: Bounded arrays, loop invariant synthesis, pointer-provenance memory safety, and C++ `constexpr`/contract verification with independent Lean 4 / SMT certificates.
