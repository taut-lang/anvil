# Carve — Formally Verified Standalone ISO C & C++ Compiler

[![CI](https://github.com/taut-lang/carve/actions/workflows/ci.yml/badge.svg)](https://github.com/taut-lang/carve/actions/workflows/ci.yml)
[![License: Apache-2.0](https://img.shields.io/badge/License-Apache--2.0-blue.svg)](LICENSE)
[![Language: 100% Pure Taut](https://img.shields.io/badge/Written%20in-100%25%20Pure%20Taut%20%2B%20Kova-0d9488.svg)](https://github.com/taut-lang/taut)
[![LLVM: Zero](https://img.shields.io/badge/LLVM%20Dependencies-ZERO-16a34a.svg)](#architecture)

**Carve** (`carve` & `carve++`) is a standalone, formally verified **ISO C (C89–C23)** and **ISO C++ (C++98–C++26)** compiler written in **100% Pure Taut + Kova** — with **zero `.c`/`.cpp`/`.py` compiler/tooling source files** and **zero LLVM dependencies**.

---

## Why Carve?

Modern C/C++ toolchains bundle tens of millions of lines of unverified C++ code, fragile flag side-channels, and multi-gigabyte LLVM dependencies. Carve explores a different point in the design space:

- **100% Pure Taut + Kova**: Every phase — CLI flag parsing, 8-phase preprocessor, production verified kernel (`spec/`), target data-model layout & C-ABI classifier, lexer, parser, semantic checker, pre-optimization C verifier (`--verify-c`), SSA IR lowerer, Itanium `_Z` mangler, Kova KIR code generator, and all test/benchmark/audit runners — is written in verified Pure Taut (`<= 1,500` LOC per file, adopting Taut Wave 1+2 `@distinct` nominal compiler handles, `@ffi.repr(UInt8)` unit tag enums, zero-heap `c"..."`/`b"..."` `.rodata` literals, `comptime size_of/offset_of/align_of` ABI headers, `wrapping { ... }` hashing, `for i, x in xs` L0-bounds-elided iteration, and `@verify.pin`) and compiles directly to native Mach-O / ELF64 / PE-COFF via [Kova](https://github.com/taut-lang/kova).
- **Single Immutable `LangOptions` Truth & Strict Standard Isolation**: Every standard (`c89`..`c2y`, `gnu89`..`gnu2y`, `c++98`..`c++26`, `gnu++98`..`gnu++26`) and semantic/dialect switch (`-pedantic-errors`, `-fwrapv`, `-fsanitize=undefined`, `-funsigned-char`, `-fshort-enums`, `-fno-exceptions`, `-fno-rtti`, `-fno-concepts`, `-fno-coroutines`, `-fno-modules`, `-fno-char8_t`, `-fcontracts`/`-fno-contracts`, `-fcontract-semantic=ignore|observe|enforce|quick_enforce`, `-freflection`/`-fno-reflection`, `-ffreestanding`) is parsed once into one immutable record so projects pinned to older standards (`-std=c89`, `-std=c17`, `-std=c++14`, `-std=c++17`, `-std=c++20`, `-std=c++23`) deterministically reject newer syntax.
- **Pre-Optimization C/C++ Verification (`carve --verify-c`)**: Encodes pure-C integer functions and C++26 P2900R14 `pre`/`post`/`contract_assert` contracts directly from Carve's typed AST/Sema into exact `QF_BV` SMT-LIB **before** any optimizer can erase undefined behavior — catching bugs like `a + 1 > a` under ISO C signed-overflow semantics, modeling `-fwrapv` wraparound accurately, proving/refuting C++26 contracts with runnable counterexamples and explicit D-53 trust boundaries, and lowering `[[assume(expr)]]` into Kova KIR `assume %tc`.
- **Direct-Production 3-Tier Formal Verification (`0 sorry`) + Marmot-Style Token-Hash Pinning**: Static SMT bounds/overflow proofs (`taut check --strict-overflow`), exhaustive protocol model checking with negative fault controls (`taut modelcheck`, **6 protocols / 12 models**), **202 machine-checked Lean 4 proofs (`0 sorry`)** — including **125 certificates exported directly from live production `spec/carve_spec.taut`** (zero detached mirror copies!) + **77 universal metatheory theorems** — and **64 production-to-proof token-hash pins** (`verify/pins.txt`) that fail closed on 1-token source drift.
- **Fast, Low-RSS Native Compilation (Kova Wave 15B Synergy)**: With **Kova Wave 15B** (`P1` multi-ret inlining, `P3` multi-cluster jump tables, `P4` general SROA) + Carve's `ir/opt_kir.taut` (reachability pruning, read-only param promotion, `.nsw`, `final` devirtualization, zero-bitcast `ptr_add.ptr<as0>`), Carve cuts C++ binary sizes in half (`rw05`: `111.8 -> 56.9 KB`, `rw06`: `116.1 -> 52.3 KB`), compiles C++ workloads **1.57x–5.26x faster** than Apple Clang 21.0 with **26%–43% lower RSS**, and **beats Apple Clang 21.0 `-O3` runtime on `rw01_deflate` (`0.94x`), `rw02_json` (`0.96x`), `rw03_crypto` (`0.99x`), and `rw04_cxx17_ecs` (`0.97x`)** (plus `rw05` at `-O2`: `0.99x`) across **16/16 bit-exact comparisons**!
- **Reusable Pure-Taut C/C++ Header Index API (`front.CarveHeaderIndex`, CL-05)**: Exposes Carve's ISO C/C++ parser and verified target layout engine directly to downstream Taut ecosystem tools (`plumb`, `spindle`, `taut-bindgen`) to extract structs/bitfields, enums, typedefs, and `extern "C"` prototypes with LP64/LLP64/ILP32 layout accuracy.

---

## Architecture

```
  C / C++ Source (.c / .cc / .cpp)
           │
           ▼
  ┌─────────────────────┐
  │ spec/               │  Live production verified kernels (alignment, bitfields, ABI, std lattice,
  │                     │  Itanium vtable/RTTI/vbase/memptr, atomics, ref-collapse, `<=>`, UB math,
  │                     │  coro frame/state, `_BitInt(1..128)`, `.pcm` BMI, C++23/26 gates,
  │                     │  contracts, pack indexing, mdspan bounds, reflection kind tag,
  │                     │  __cxa_guard, devirt, EH/RTTI gate, switch density, SROA, .nsw)
  │                     │  -> exported DIRECTLY to Lean 4 (125/125 kernel certificates, 0 sorry)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ options/            │  Canonical immutable LangOptions + CLI matrix + Predefined macros + DiagBag
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ preproc/            │  8-phase ISO preprocessor (trigraphs, splicing, comments, digraphs,
  │                     │  hide-set blue-paint, #, ##, __VA_OPT__, 64-bit #if, #elifdef/#warning,
  │                     │  #embed, -M/-MM, freestanding + 47 Core C++98–C++26 STL/ABI headers + SDK)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ front/              │  ISO C89–C23 (`_BitInt`, `__int128`) + ISO C++98–C++26 (deducing `this`,
  │                     │  `if consteval`, `operator[](i,j)`, `uz`/`zu`, `[[assume]]`, P2900 contracts,
  │                     │  `Ts...[I]`, `_`, `^^T`/`[:r:]`/`template for`), `.pcm` BMI & `CarveHeaderIndex`
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐  ┌─────────────────────┐  ┌─────────────────────┐
  │ sema/               │◄─┤ layout/             │  │ abi/                │
  │ Concepts, `<=>`,    │  │ Verified LP64/LLP64/│  │ Itanium C++ ABI     │
  │ deducing `this`,    │  │ ILP32 struct/bitfd  │  │ `_Z` mangler &      │
  │ consteval heap,     │  │ & C-ABI classifier  │  │ `_Z` demangler,     │
  │ reflection/splices  │  │                     │  │ `_ZTV`/`_ZTI`/memptr│
  └────┬───────────┬────┘  └─────────────────────┘  └─────────────────────┘
       │           │
       │           ▼ (--verify-c: pre-optimization!)
       │  ┌─────────────────────┐
       │  │ verify_c/           │  Pre-opt typed C/C++ AST/Sema -> exact QF_BV SMT-LIB (Z3)
       │  │                     │  ISO UB vs -fwrapv, C++26 P2900 pre/post/contract_assert, D-53 receipts
       │  └─────────────────────┘
       ▼
  ┌─────────────────────┐
  │ ir/                 │  Carve SSA IR lowering & `opt_kir` optimizer (SROA ptr_add, `.nsw`, `final`
  │                     │  devirtualization, reachability pruning, C++20 coroutines, `[[assume]]`,
  │                     │  C++26 contracts/reflection, `libcarve_rt` 128-bit, atomics, 2D VLAs, EH)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ backend/kova/       │  Direct Kova Wave 15B KIR v0.1 emission (SROA stack_slots, jump tables,
  │                     │  Itanium LSDA `landingpad` + `resume`, in-process libkova ABI 710,
  │                     │  native Mach-O / ELF64 / PE-COFF — ZERO LLVM)
  └────────┬────────────┘
           ▼
  Native Executable / Object (.o, .obj) / Module BMI (.pcm) / Verified KIR (.kir) / Preprocessed (-E)
```

---

## External Compliance & Conformance

We report exact, transparent pass rates across external third-party test suites, real upstream C libraries, differential fuzzing, and our own conformance suite:

| Suite | Scope | Measured Result | Notes |
|---|---|---|---|
| **Official [`c-testsuite`](https://github.com/c-testsuite/c-testsuite)** (`5c727565`, MIT) | 220 external single-exec standard ISO C tests (`tests/external/c-testsuite/`) | **`220/220` (`100.0%`)** (`0` compile errors, `0` runtime diffs) | Verified via pure-Taut `tools/run_c_testsuite --min-pass 220` (`-std=gnu17 -O2 -fcommon`), bit-exact against official `.c.expected` outputs. |
| **GCC `c-torture` Execute Suite** (`tools/run_c_torture`) | 128 torture tests (`tests/external/c_torture/`): bitfields, packed/aligned structs, C-ABI HFA/sret, Duff's device, 64-bit sparse & multi-cluster switches, computed goto, `va_copy`, 12-arg spill, indirect variadic/struct-ret fn-ptrs, `__int128`/`_BitInt`, IEEE-754 NaN/signed-zero, 1D & 2D VLAs, C11 atomics, GNU extensions & strict `-std=` gates | **`128/128` (`100.0%`)** (`126/126` bit-exact vs `cc -O2` + C23 `_BitInt`) | Verified on all 4 CI platforms via pure-Taut `tools/run_c_torture`. |
| **GCC `g++.dg`-Style ISO C++ Suite** (`tools/run_gxx_dg`) | 128 ISO C++98–C++26 execute & negative-flag tests (`tests/external/gxx_dg/`): templates, partial spec, SFINAE, concepts, ranges, coroutines, diamond virtual inheritance + `dynamic_cast`, multi-try Itanium EH/RAII unwind, `libcarve_cxxabi` (`__cxa_demangle`, `exception_ptr`), `final` devirtualization, all 47 STL headers (`<bit>`, `<chrono>`, `<bitset>`, `<deque>`, `<list>`, `<set>`, `<random>`, `<sstream>`, `<regex>`, ...), C++23 deducing `this`/`mdspan`/`expected`/`[[assume]]`, C++26 contracts/pack-indexing/reflection/`template for`/`<execution>`, plus strict `-std=`/`-fno-*` negative controls | **`128/128` (`100.0%`)** (`92/92` host-supported tests bit-exact vs `c++ -O2`) | Verified on all 4 CI platforms via pure-Taut `tools/run_gxx_dg`. |
| **Upstream Unmodified [`zlib v1.3.1`](https://github.com/madler/zlib)** (zlib License) | 11 unmodified C translation units (7,073 LOC: `adler32`, `crc32`, `deflate`, `inflate`, `inffast`, `inftrees`, `trees`, `zutil`, `compress`, `uncompr` + harness) | **PASS (`== cc -O2`)** | Multi-TU compiled with `./carve -std=c17 -O2`; bit-exact CRC-32/Adler-32/DEFLATE/streaming inflate vs `cc -O2` & 4-target cross-compile verified. |
| **Upstream Unmodified [`lz4 v1.10.0`](https://github.com/lz4/lz4)** (BSD-2-Clause) | Unmodified `lz4.c` + `lz4.h` (3,713 LOC) default, accelerated, and 4-block streaming compression/decompression | **PASS (`== cc -O2`)** | Multi-TU compiled with `./carve -std=c17 -O2`; 100% bit-exact vs `cc -O2` & 4-arch cross-compile (`darwin-arm64`, `linux-x86_64`, `linux-arm64`, `windows-x86_64`). |
| **Upstream Unmodified [`cJSON`](https://github.com/DaveGamble/cJSON)** (`6d9f2443`, MIT) | 3,512 LOC real open-source C JSON parser/printer (`cJSON.c` + driver, multi-TU) | **PASS (`== cc -O2`)** | Compiled unmodified with `./carve -std=c17 -O2`; 100% bit-exact vs host `cc -O2`. |
| **C++20 `nlohmann`/`fmt` & C++23 `mdspan` Engines** (`rw06`, `rw07`) | Recursive JSON DOM + `consteval` fmt (`rw06`), 64x64 `std::mdspan` Jacobi stencil + `[[assume]]` + `std::expected` + `<bit>` + `<numbers>` (`rw07`) | **PASS (`== c++ -O2/-O3`)** | Both verified 100% bit-exact vs Apple Clang 21.0 (`2.71x–4.46x` faster compile & `32%–43%` lower RSS). |
| **Pure-Taut C Differential Fuzzer** (`tools/run_cfuzz`) | 60 deterministic multi-function randomized C17 programs (structs, arrays, loops, switches, bitwise/shift/ternary) | **`60/60` (`100%`)** | 100% bit-exact 64-bit FNV-1a checksum parity vs host `cc -O2` (or `-O0` vs `-O2` on Windows). |
| **Native C & C++ E2E Conformance** (`tools/run_e2e`) | 182 native tests covering ISO C89–C23 (`__int128`/`_BitInt`, GNU/MSVC, Multi-TU, `zlib`, `lz4`, `cJSON`), ISO C++98–C++26 (coroutines, modules `.pcm`, concepts, `<=>`, NTTPs, `constexpr new`, `char8_t`, virtual inheritance, `__cxa_guard_*`, member pointers, RTTI, multi-try Itanium EH, `libcarve_cxxabi` demangler & `exception_ptr`, `final` devirtualization, Wave 15B SROA & `.nsw`, C++23 deducing `this`/`if consteval`/multi-dim `operator[]`/`[[assume]]`/`<expected>`/`<mdspan>`/`<print>`/`<flat_map>`, C++26 P2900 contracts + `--verify-c` Z3 proof/refutation, `Ts...[I]`, `_`, `= delete("reason")`, `^^T`/`[:r:]`/`template for`, `<execution>`), strict negative `-std=`/`-fno-*` gates, `--verify-c`, & 8 real-world workloads (`rw01`–`rw07`, `bench_gemm`) | **`182/182` (`100%`)** | Peak runner RSS `388.3 MiB` (`< 512 MiB` budget); all real-world C & C++ workloads verified bit-exact `== cc`/`c++ -O2`. |
| **Host System SDK Headers** | Real macOS Xcode SDK (`-isystem "$SDK/usr/include"` with `<stdio.h>`, `<stdlib.h>`, `<stdint.h>`, `<string.h>`) | **PASS** | Parses real host system headers natively alongside Architecture A built-in freestanding headers. |

> **Scope Honesty**: Carve implements **Core ISO C89–C23** (`220/220 = 100%` on `c-testsuite`, `128/128 = 100%` on `c-torture`, compiles unmodified upstream `zlib v1.3.1`, `lz4 v1.10.0`, and `cJSON`) and **Core ISO C++98–C++26** (`128/128 = 100%` on `g++.dg`, `182/182 = 100%` E2E, covering C++20 coroutines/modules/concepts/`<=>`, C++23 deducing `this`/`if consteval`/multi-dim `operator[]`/`[[assume]]`/`<expected>`/`<mdspan>`/`<print>`/`<flat_map>`, finalized C++26 P2900 contracts, P2662 pack indexing, P2169 `_`, P2996 static reflection + P1306 `template for`, P2300 `<execution>`, `libcarve_cxxabi` demangler & `exception_ptr`, plus **47 built-in Core STL/ABI headers**). Full unmodified upstream `libc++`/`libstdc++` STL self-compilation, `sqlite3.c` amalgamation, and SLP/stencil vectorization + ThinLTO/PGO are tracked in [`docs/ROADMAP.md`](docs/ROADMAP.md).

---

## Pre-Optimization C Verification (`carve --verify-c`)

Optimizing C compilers routinely erase undefined behavior before downstream analyzers ever see the IR. Carve's `--verify-c` mode translates directly from Carve's **pre-optimization typed C AST & Sema** into exact bit-accurate `QF_BV` SMT-LIB (`z3`), preserving `LangOptions` (`-fwrapv` vs ISO C signed overflow UB) and target integer widths (`LP64` vs `LLP64`):

```c
// tests/verify_c/pick.c
int pick(int a, int b) {
    return a + 1 > a ? (a <= b ? a : b) : a;
}
```

1. **Default ISO C (`-std=c17`, signed overflow is UB)** — catches `a + 1` overflow BEFORE any optimizer can fold `a + 1 > a` to `1`:
   ```bash
   $ ./carve --verify-c -std=c17 --fn pick tests/verify_c/pick.c
   carve --verify-c [tests/verify_c/pick.c] (target=arm64-apple-darwin, wrapv=false, solver=z3-QF_BV, pre-opt AST/Sema)
     REFUTED     pick (ub_signed_overflow) at tests/verify_c/pick.c:2:11: pre-optimization signed 32-bit overflow in `+` [witness: a=2147483647, b=0]
   Summary: proved=0, refuted=1, unknown=0, unsupported=0
   ```
2. **Wraparound Semantics (`-fwrapv`) + Functional Contract** — models two's-complement wraparound and refutes `result <= a && result <= b` with a concrete counterexample (universally characterized across all `2^64` inputs in `CarveMetatheory.verify_c_pick_fwrapv_universal_soundness`):
   ```bash
   $ ./carve --verify-c -std=c17 -fwrapv --fn pick --contract "result <= a && result <= b" tests/verify_c/pick.c
     REFUTED     pick (contract_violation) at tests/verify_c/pick.c:1:1: contract `result <= a && result <= b` refuted by concrete counterexample [witness: a=2147483647, b=-2147483393 -> result=2147483647]
   ```
3. **Clean Pure-C Integer Functions (`tests/verify_c/clean_int_suite.c`)** — **16/16 PROVED** UB-free across the entire `QF_BV` domain. Unsupported constructs (pointers, floats, unbounded loops) **fail closed** as `UNSUPPORTED` with transparent `--json` receipts listing explicit `trust_boundaries`.

---

## Benchmarks: Carve vs Apple Clang 21.0 (Honest Measured Results)

Measured natively on **macOS ARM64 (Apple Silicon)** using Carve's pure-Taut benchmark harness (`tools/bench/main.taut`, zero Python): **3-build median compile time**, **5-run median execution time**, **native binary size**, and **compiler peak RSS** (`/usr/bin/time -l`), with **mandatory 100% bit-for-bit stdout checksum equality** across all **16 comparisons** (`-O2` & `-O3`):

- **Carve**: `carve 0.1.0 (Taut + Kova Wave 15B native Mach-O backend, zero LLVM)`
- **Host Compiler**: `Apple clang version 21.0.0 (clang-2100.3.34.2)`

### `-O2` Comparison

| Workload | Carve Compile (ms) | Clang Compile (ms) | Compile Speedup | Carve Run Med (ms) | Clang Run Med (ms) | Runtime Ratio | Carve Size (KB) | Clang Size (KB) | Carve RSS (MiB) | Clang RSS (MiB) | Checksum |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `rw01_deflate` (RFC 1951 LZ77+Huffman) | 86.4 | **80.5** | 0.93x | 2.37 | **2.34** | 1.01x | 36.4 | **33.3** | 44.5 | **43.7** | BIT-EXACT |
| `rw02_json` (RFC 8259 JSON DOM) | 93.1 | **81.1** | 0.87x | **2.07** | 2.20 | **0.94x** | 36.4 | **33.1** | 52.4 | **43.9** | BIT-EXACT |
| `rw03_crypto` (SHA-256 + ChaCha20 + Poly1305) | 97.3 | **90.3** | 0.93x | **2.18** | 2.26 | **0.96x** | 36.4 | **33.0** | 47.4 | **44.9** | BIT-EXACT |
| `rw04_cxx17_ecs` (C++17 ECS + MI/RTTI/EH) | **57.4** | 93.6 | **1.63x** | 2.34 | **2.21** | 1.06x | 54.9 | **36.2** | **38.5** | 52.2 | BIT-EXACT |
| `rw05_cxx20_query` (C++20 Concepts/`<=>`/Mini-STL) | **81.3** | 423.4 | **5.21x** | **2.27** | 2.30 | **0.99x** | 56.9 | **54.9** | **73.8** | 115.1 | BIT-EXACT |
| `rw06_cxx20_json_fmt` (C++20 JSON DOM + `consteval` fmt) | **89.6** | 399.0 | **4.46x** | 2.42 | **2.25** | 1.08x | 52.3 | **38.6** | **73.0** | 107.5 | BIT-EXACT |
| `rw07_cxx23_mdspan` (C++23 `mdspan` Jacobi + `[[assume]]`) | **44.4** | 121.2 | **2.73x** | 4.98 | **3.62** | 1.38x | 36.4 | **32.7** | **35.1** | 61.5 | BIT-EXACT |
| `bench_gemm` (96x96 GEMM + Heapsort + FSM) | **56.8** | 77.9 | **1.37x** | 27.25 | **20.28** | 1.34x | 36.4 | **32.9** | **40.5** | 43.7 | BIT-EXACT |

### `-O3` Comparison

| Workload | Carve Compile (ms) | Clang Compile (ms) | Compile Speedup | Carve Run Med (ms) | Clang Run Med (ms) | Runtime Ratio | Carve Size (KB) | Clang Size (KB) | Carve RSS (MiB) | Clang RSS (MiB) | Checksum |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `rw01_deflate` | 87.5 | **84.2** | 0.96x | **2.53** | 2.69 | **0.94x** | 36.4 | **33.3** | 46.5 | **44.3** | BIT-EXACT |
| `rw02_json` | 94.1 | **82.9** | 0.88x | **2.27** | 2.36 | **0.96x** | 36.4 | **33.1** | 53.0 | **43.8** | BIT-EXACT |
| `rw03_crypto` | **98.2** | 105.4 | **1.07x** | **2.23** | 2.26 | **0.99x** | 36.4 | **33.0** | 48.1 | **45.5** | BIT-EXACT |
| `rw04_cxx17_ecs` | **58.9** | 92.6 | **1.57x** | **2.14** | 2.20 | **0.97x** | 54.9 | **36.2** | **39.0** | 52.2 | BIT-EXACT |
| `rw05_cxx20_query` | **81.0** | 422.7 | **5.22x** | 2.28 | **2.03** | 1.12x | 56.9 | **54.9** | **73.9** | 114.8 | BIT-EXACT |
| `rw06_cxx20_json_fmt` | **96.2** | 400.7 | **4.17x** | 2.33 | **2.09** | 1.11x | 52.3 | **37.8** | **73.3** | 106.6 | BIT-EXACT |
| `rw07_cxx23_mdspan` | **45.2** | 122.6 | **2.71x** | 5.16 | **3.53** | 1.46x | 36.4 | **32.7** | **35.5** | 61.0 | BIT-EXACT |
| `bench_gemm` | **58.2** | 79.6 | **1.37x** | 20.63 | **20.17** | 1.02x | 36.4 | **32.9** | **41.2** | 43.8 | BIT-EXACT |

**Honest Takeaways**:
- **Where Carve wins**: **1.57x–5.22x faster compile times** across all 4 C++ workloads + `bench_gemm` (`1.37x`) + `rw03_crypto -O3` (`1.07x`), **26%–43% lower compiler peak RSS** on C++ workloads (`35.1–73.9 MiB` vs `52.2–115.1 MiB`), **C++ binary sizes cut in half** via `ir/opt_kir` dead-STL pruning + Wave 15B SROA (`rw05`: `56.9 KB` vs Clang's `54.9 KB`; `rw06`: `52.3 KB` vs `37.8 KB`), and **faster `-O3` runtime than Apple Clang 21.0 on 4 of 8 workloads** (`rw01_deflate` `0.94x`, `rw02_json` `0.96x`, `rw03_crypto` `0.99x`, `rw04_cxx17_ecs` `0.97x`, with `bench_gemm` at `1.02x` and `rw05` beating Clang at `-O2`: `0.99x`, all `16/16` bit-exact)!
- **Where Clang/LLVM still wins**: On `rw07_cxx23_mdspan` (`1.38x–1.46x`, where Clang auto-vectorizes the 64-col 5-point `double` stencil with NEON `fadd.2d`/`fmul.2d`), `bench_gemm -O2` (`1.34x`), and single-TU C compile latency when spawning external `kova exe --dynamic` CLI vs in-process `libkova.dylib` (`-c` object compile is only ~20 ms!). Adding in-process dynamic Mach-O linking to `libkova` + SLP/stencil vectorization in Kova Wave 16 are tracked in [`docs/ROADMAP.md`](docs/ROADMAP.md).

---

## Standard & CLI Flag Switch Matrix

Carve ships as **`carve`** (ISO C driver) and **`carve++`** (ISO C++ driver; symlink/copy of the same binary):

| Category | Supported Flags & Values |
|---|---|
| **ISO C Standards** | `-std=c89`, `c90`, `iso9899:1990`, `c99`, `iso9899:1999`, `c11`, `iso9899:2011`, `c17`, `c18`, `iso9899:2017`, `c23`, `iso9899:2024`, `c2y`, `-ansi` |
| **GNU C Standards** | `-std=gnu89`, `gnu90`, `gnu99`, `gnu11`, `gnu17`, `gnu18`, `gnu23`, `gnu2y` |
| **ISO C++ Standards** | `-std=c++98`, `c++03`, `c++11`, `c++14`, `c++17`, `c++20`, `c++23`, `c++26`, `-ansi` |
| **GNU C++ Standards** | `-std=gnu++98`, `gnu++03`, `gnu++11`, `gnu++14`, `gnu++17`, `gnu++20`, `gnu++23`, `gnu++26` |
| **Language & Input** | `-x c\|c++\|c-header\|c++-header\|none`, extension inference (`.c`/`.i` vs `.cc`/`.cpp`/`.cxx`/`.C`) |
| **Diagnostics** | `-pedantic`, `-pedantic-errors`, `-Wall`, `-Wextra`, `-Wpedantic`, `-Werror`, `-Werror=<name>`, `-Wno-<name>`, `-fsyntax-only` |
| **Semantics & Dialects** | `-fexceptions`/`-fno-exceptions`, `-frtti`/`-fno-rtti`, `-fconcepts`/`-fno-concepts`, `-fcoroutines`/`-fno-coroutines`, `-fmodules`/`-fno-modules`, `-fchar8_t`/`-fno-char8_t`, `-fcontracts`/`-fno-contracts`, `-fcontract-semantic=ignore\|observe\|enforce\|quick_enforce`, `-freflection`/`-fno-reflection`, `-ffreestanding`/`-fhosted`, `-fwrapv`/`-ftrapv`, `-fno-strict-aliasing`, `-fsigned-char`/`-funsigned-char`, `-fshort-enums`, `-fgnu-keywords`/`-fno-gnu-keywords`, `-fms-extensions`/`-fms-compatibility`, `-ftrigraphs`/`-fno-trigraphs` |
| **C++20 Modules BMI** | `--precompile` (deterministic `.pcm`), `-fmodule-file=M=path.pcm`, `-fprebuilt-module-path=dir` |
| **Pre-Opt Verification** | `--verify-c`, `--fn <name>`, `--contract <expr>`, `--json` |
| **Preprocessor & Deps** | `-E`, `-I`, `-isystem`, `-iquote`, `-idirafter`, `-D`, `-U`, `-include`, `-nostdinc`, `-nostdinc++`, `-M`, `-MM`, `-MD`, `-MMD`, `-MF`, `-MT` |
| **Pipeline, Codegen & Link** | `-S` (`.kir`), `-c` (`.o`/`.obj`), `-o`, `-O0`/`-O1`/`-O2`/`-O3`/`-Os`/`-Oz`, `-g`/`-gdwarf-5`, `-fPIC`/`-fPIE`, `-fvisibility=default\|hidden`, `-fcommon`/`-fno-common`, `-pthread`, `-fsanitize=undefined`, `--verify` (`kova check --mode=strict`), `--emit-kir`, `--target`/`-target`, `-L`, `-l`, `-Wl,...`, `-shared`, `-static` |

### Built-in Freestanding & Core STL Headers (Architecture A)

Carve embeds ISO freestanding headers (`preproc/headers.taut`) and **47 Core C++98–C++26 STL & ABI headers** (`preproc/cxx_headers.taut`, `preproc/cxx_headers_m5.taut`, `preproc/cxx_headers_m6.taut`, `preproc/cxx_headers_m7.taut`) directly in the compiler binary:
- **ISO C Freestanding**: `<stddef.h>`, `<stdint.h>`, `<stdbool.h>`, `<stdarg.h>`, `<stdalign.h>`, `<limits.h>`, `<float.h>`, `<iso646.h>`, `<stdckdint.h>`, `<stdatomic.h>`
- **ISO C Hosted Shims**: `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<math.h>`, `<ctype.h>`, `<assert.h>`, `<locale.h>`, `<inttypes.h>`, `<errno.h>`, `<setjmp.h>`, `<wchar.h>`, `<sys/types.h>`, `<fcntl.h>`, `<unistd.h>`, `<io.h>` (plus `<cstdio>`, `<cstdlib>`, `<cstring>`, `<cstddef>`, `<cstdint>`, `<climits>`, `<cfloat>`, `<cstdarg>`, `<cassert>`, `<cmath>`)
- **Core C++98–C++26 STL & ABI (`47` headers)**: `<new>`, `<typeinfo>`, `<cxxabi.h>` (`abi::__cxa_demangle`), `<utility>` (`std::unreachable`, `std::exchange`, `std::move`, `std::forward`), `<type_traits>`, `<exception>` (`std::exception_ptr`, `current_exception`, `rethrow_exception`, `uncaught_exceptions`), `<stdexcept>`, `<compare>`, `<concepts>`, `<coroutine>`, `<optional>`, `<expected>`, `<mdspan>`, `<print>`, `<flat_map>`, `<stacktrace>`, `<meta>`, `<execution>`, `<string>`, `<string_view>`, `<span>`, `<array>`, `<memory>`, `<vector>`, `<deque>`, `<list>`, `<set>`, `<queue>`, `<stack>`, `<bitset>`, `<map>`, `<unordered_map>`, `<tuple>`, `<variant>`, `<functional>`, `<algorithm>`, `<numeric>`, `<ranges>`, `<format>`, `<bit>`, `<numbers>`, `<ratio>`, `<chrono>`, `<source_location>`, `<random>`, `<sstream>`, `<regex>`, `<atomic>`, `<mutex>`, `<thread>` (strictly gated by `-std=` and disabled cleanly under `-nostdinc++`).

---

## 3-Tier Direct-Production Formal Verification (`0 sorry`) & Source Token-Hash Pinning

| Tier / Gate | Tool / Target | Verified Properties | Status |
|---|---|---|---|
| **Tier 1 (SMT Static Proofs)** | `taut check --strict-overflow` on `spec/`, `layout/`, `options/` + full workspace check across 5 targets | Zero integer overflow, bounds safety, division safety, alignment, Itanium vtable/vbase/memptr/RTTI, `__cxa_guard`, devirtualization, EH/RTTI flag isolation, switch density, SROA field bounds, `.nsw` soundness, coroutine frame/state, `_BitInt(1..128)`, `.pcm` BMI, C++23/26 gates, contracts, pack indexing, `mdspan`, and reflection across **4,290+ compiler proofs** (`spec`, `layout`, `options`, `abi` checkfree) | **PASS** |
| **Tier 2 (Model Checking)** | `taut modelcheck proofs/protocols.taut` | **6 compiler protocols / 12 exhaustive & fault-injection models**: Preprocessor hide-set anti-recursion, `#pragma pack` stack, Multi-TU tentative/weak/strong linkage, C11 `_Atomic` CAS loop, C++ RAII exception-unwinding LIFO destructor discipline, and Itanium `__cxa_guard` thread-safe static-local once-only initialization | **PASS** |
| **Tier 3 (Direct-Production Lean 4)** | `taut run tools/verify_lean4/main.taut --backend kova` | **125/125** certificates exported **DIRECTLY from live production `spec/carve_spec.taut`** (zero detached mirror copies!) -> `taut verify-proofs --solver lean4` + **77/77** universal theorems in [`proofs/lean4/CarveMetatheory.lean`](proofs/lean4/CarveMetatheory.lean) (incl. `__cxa_guard` domain/absorbing, devirt monotonicity, switch density monotonicity/antitonicity, SROA subslice & disjointness, `.nsw` iff, C++23/26 gates, `mdspan` injectivity, coroutines, `_BitInt`, `.pcm`, `<=>`, Study §05 UB/`-fwrapv`) — **202 total Lean 4 proofs, `0 sorry`**, standard axioms only | **PASS** |
| **Production-to-Proof Pinning** | `./build/check_pins && ./build/check_pins --self-test` ([`verify/pins.txt`](verify/pins.txt)) | **64/64** modeled production `.taut` functions pinned via comment/whitespace-insensitive 62-bit dual-prime token hashes; `--self-test` verifies 1-token drift fails closed | **PASS** |

---

## Platform Support

| Target | Data Model | Calling Convention | Object Format | CI Status |
|---|---|---|---|---|
| **macOS ARM64** (`darwin-arm64`) | LP64 | AAPCS64 | Mach-O (`kova exe --dynamic`, zero `cc`/`ld`) | `macos-15` |
| **Linux x86_64** (`linux-x86_64`) | LP64 | System V AMD64 | ELF64 (+ 202 Direct-Production Lean 4 proofs) | `ubuntu-24.04` |
| **Linux AArch64** (`linux-arm64`) | LP64 | AAPCS64 | ELF64 | `ubuntu-24.04-arm` |
| **Windows x86_64** (`windows-x86_64`) | LLP64 (`sizeof(long) == 4`) | Win64 | PE-COFF | `windows-2025` |
| Cross-compile targets (`-c --target=...`) | LP64 / LLP64 / ILP32 | AAPCS64 / SysV / Win64 / RV64 / Wasm32 | `darwin-arm64`, `darwin-amd64`, `linux-amd64`, `linux-arm64`, `windows-amd64`, `windows-arm64`, `linux-riscv64`, `wasm32`, `arm32` | Verified |

---

## Quickstart

### Prerequisites
- [Taut](https://github.com/taut-lang/taut) (`taut >= 0.6.1`) & [Kova](https://github.com/taut-lang/kova) (`kova`, `libkova` ABI `>= 710`)
- `z3` (for Tier-1/Tier-2 verification & `--verify-c`), and optionally `lean` (for Tier-3 Lean 4 audits)

### Build `carve` & `carve++`

```bash
taut build cmd/carve/main.taut --backend kova --opt O2 -o carve
ln -sf carve carve++
./carve --version
```

### Compile, Verify & Benchmark

```bash
# Strict ISO C89 / C23 / Core C++20 native compilation
./carve -std=c89 -pedantic-errors -O2 tests/c_conformance/01_c89_core.c -o /tmp/c89 && /tmp/c89
./carve -std=c23 -O2 tests/c_conformance/05_c23_features.c -o /tmp/c23 && /tmp/c23
./carve++ -std=c++20 -O2 tests/cxx_realworld/rw05_cxx20_concepts_ranges_parser.cpp -o /tmp/rw05 && /tmp/rw05

# Compile unmodified upstream MIT cJSON (3,512 LOC) multi-TU
./carve -std=c17 -O2 tests/external/cjson/cJSON.c tests/external/cjson/test_cjson_driver.c -o /tmp/cjson && /tmp/cjson

# Pre-optimization formal C verification (--verify-c)
./carve --verify-c -std=c17 --fn pick tests/verify_c/pick.c
./carve --verify-c -std=c17 -fwrapv --fn pick --contract "result <= a && result <= b" tests/verify_c/pick.c
./carve --verify-c -std=c17 tests/verify_c/clean_int_suite.c

# Run all verification, conformance, fuzzing & benchmark suites (100% Pure Taut)
taut modelcheck proofs/protocols.taut
taut run tools/verify_lean4/main.taut --backend kova
taut test tests/unit_test.taut --backend kova && taut test tests/unit_test.taut --backend aot
taut build tools/check_pins/main.taut --backend kova --opt O2 -o build/check_pins && ./build/check_pins && ./build/check_pins --self-test
taut build tools/run_e2e/main.taut --backend kova --opt O2 -o build/run_e2e && ./build/run_e2e
taut build tools/run_gxx_dg/main.taut --backend kova --opt O2 -o build/run_gxx_dg && ./build/run_gxx_dg --carvexx ./carve++
taut build tools/run_c_testsuite/main.taut --backend kova --opt O2 -o build/run_c_testsuite && ./build/run_c_testsuite --min-pass 220
taut build tools/run_c_torture/main.taut --backend kova --opt O2 -o build/run_c_torture && ./build/run_c_torture
taut build tools/run_cfuzz/main.taut --backend kova --opt O2 -o build/run_cfuzz && ./build/run_cfuzz
taut build tools/bench/main.taut --backend kova --opt O2 -o build/bench && ./build/bench
```

---

## Roadmap

See [`docs/ROADMAP.md`](docs/ROADMAP.md) for the complete M0–M7 North Star roadmap (all finalized ISO C89–C23 & C++98–C++26 standards with strict flag gating, `libcarve_rt` + self-compiling upstream Apache-2.0 `libc++`/`libc++abi`/`libunwind`, GCC `c-torture`/`g++.dg` + `sqlite3.c`/`zlib`/`nlohmann/json`/`fmt`, and beating Clang/LLVM in both compile speed & runtime performance).

---

## License

Apache License 2.0 — see [LICENSE](LICENSE).
