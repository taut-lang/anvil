# Anvil — Formally Verified Standalone ISO C & C++ Compiler

[![CI](https://github.com/taut-lang/anvil/actions/workflows/ci.yml/badge.svg)](https://github.com/taut-lang/anvil/actions/workflows/ci.yml)
[![License: Apache-2.0](https://img.shields.io/badge/License-Apache--2.0-blue.svg)](LICENSE)
[![Language: 100% Pure Taut](https://img.shields.io/badge/Written%20in-100%25%20Pure%20Taut%20%2B%20Kova-0d9488.svg)](https://github.com/taut-lang/taut)
[![LLVM: Zero](https://img.shields.io/badge/LLVM%20Dependencies-ZERO-16a34a.svg)](#architecture)

**Anvil** (`anvil` & `anvil++`) is a standalone, formally verified **ISO C (C89–C23)** and **ISO C++ (C++98–C++26)** compiler written in **100% Pure Taut + Kova** — with **zero `.c`/`.cpp`/`.py` compiler/tooling source files** and **zero LLVM dependencies**.

---

## Why Anvil?

Modern C/C++ toolchains bundle tens of millions of lines of unverified C++ code, fragile flag side-channels, and multi-gigabyte LLVM dependencies. Anvil explores a different point in the design space:

- **100% Pure Taut + Kova**: Every phase — CLI flag parsing, 8-phase preprocessor, production verified kernel (`spec/`), target data-model layout & C-ABI classifier, lexer, parser, semantic checker, pre-optimization C verifier (`--verify-c`), SSA IR lowerer, Itanium `_Z` mangler, Kova KIR code generator, and all test/benchmark/audit runners — is written in verified Pure Taut (`<= 1,500` LOC per file) and compiles directly to native Mach-O / ELF64 / PE-COFF via [Kova](https://github.com/taut-lang/kova).
- **Single Immutable `LangOptions` Truth & Strict Standard Isolation**: Every standard (`c89`..`c2y`, `gnu89`..`gnu2y`, `c++98`..`c++26`, `gnu++98`..`gnu++26`) and semantic/dialect switch (`-pedantic-errors`, `-fwrapv`, `-fsanitize=undefined`, `-funsigned-char`, `-fshort-enums`, `-fno-exceptions`, `-fno-rtti`, `-fno-concepts`, `-fno-coroutines`, `-fno-modules`, `-fno-char8_t`, `-fcontracts`/`-fno-contracts`, `-fcontract-semantic=ignore|observe|enforce|quick_enforce`, `-freflection`/`-fno-reflection`, `-ffreestanding`) is parsed once into one immutable record so projects pinned to older standards (`-std=c89`, `-std=c17`, `-std=c++14`, `-std=c++17`, `-std=c++20`, `-std=c++23`) deterministically reject newer syntax.
- **Pre-Optimization C/C++ Verification (`anvil --verify-c`)**: Encodes pure-C integer functions and C++26 P2900R14 `pre`/`post`/`contract_assert` contracts directly from Anvil's typed AST/Sema into exact `QF_BV` SMT-LIB **before** any optimizer can erase undefined behavior — catching bugs like `a + 1 > a` under ISO C signed-overflow semantics, modeling `-fwrapv` wraparound accurately, proving/refuting C++26 contracts with runnable counterexamples and explicit D-53 trust boundaries, and lowering `[[assume(expr)]]` into Kova KIR `assume %tc`.
- **Direct-Production 3-Tier Formal Verification (`0 sorry`) + Marmot-Style Token-Hash Pinning**: Static SMT bounds/overflow proofs (`taut check --strict-overflow`), exhaustive protocol model checking with negative fault controls (`taut modelcheck`), **174 machine-checked Lean 4 proofs (`0 sorry`)** — including **105 certificates exported directly from live production `spec/anvil_spec.taut`** (zero detached mirror copies!) + **69 universal metatheory theorems** — and **54 production-to-proof token-hash pins** (`verify/pins.txt`) that fail closed on 1-token source drift.
- **Fast, Low-RSS Native Compilation**: On macOS ARM64 with **Kova Wave 14**, `anvil` compiles C/C++ straight to a signed, runnable native Mach-O executable via `kova exe` (zero `cc`/`ld`/`codesign`) **1.51x–4.02x faster** than Apple Clang 21.0 across all 7 C/C++ benchmarks (`14/14` bit-exact), using **26%–60% less compiler peak RSS** (`17.6–80.5 MiB` vs `43.6–114.8 MiB`), while **beating Apple Clang 21.0 `-O3` runtime on 4 of 7 workloads** including **`bench_gemm -O3` (`0.99x`: `20.37 ms` vs `20.54 ms`)** and **`rw06_cxx20_json_fmt -O3` (`0.93x`, `-O2` `0.75x`)**!
- **Reusable Pure-Taut C/C++ Header Index API (`front.AnvilHeaderIndex`, CL-05)**: Exposes Anvil's ISO C/C++ parser and verified target layout engine directly to downstream Taut ecosystem tools (`plumb`, `spindle`, `taut-bindgen`) to extract structs/bitfields, enums, typedefs, and `extern "C"` prototypes with LP64/LLP64/ILP32 layout accuracy.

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
  │                     │  contracts, pack indexing, mdspan bounds, reflection kind tag)
  │                     │  -> exported DIRECTLY to Lean 4 (105/105 kernel certificates, 0 sorry)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ options/            │  Canonical immutable LangOptions + CLI matrix + Predefined macros + DiagBag
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ preproc/            │  8-phase ISO preprocessor (trigraphs, splicing, comments, digraphs,
  │                     │  hide-set blue-paint, #, ##, __VA_OPT__, 64-bit #if, #elifdef/#warning,
  │                     │  #embed, -M/-MM, freestanding + 32 Core C++98–C++26 STL headers + host SDK)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ front/              │  ISO C89–C23 (`_BitInt`, `__int128`) + ISO C++98–C++26 (deducing `this`,
  │                     │  `if consteval`, `operator[](i,j)`, `uz`/`zu`, `[[assume]]`, P2900 contracts,
  │                     │  `Ts...[I]`, `_`, `^^T`/`[:r:]`/`template for`), `.pcm` BMI & `AnvilHeaderIndex`
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐  ┌─────────────────────┐  ┌─────────────────────┐
  │ sema/               │◄─┤ layout/             │  │ abi/                │
  │ Concepts, `<=>`,    │  │ Verified LP64/LLP64/│  │ Itanium C++ ABI     │
  │ deducing `this`,    │  │ ILP32 struct/bitfd  │  │ `_Z` mangling (`ss`),│
  │ consteval heap,     │  │ & C-ABI classifier  │  │ verified `_ZTV`/    │
  │ reflection/splices  │  │                     │  │ `_ZTI`/vbase/memptr │
  └────┬───────────┬────┘  └─────────────────────┘  └─────────────────────┘
       │           │
       │           ▼ (--verify-c: pre-optimization!)
       │  ┌─────────────────────┐
       │  │ verify_c/           │  Pre-opt typed C/C++ AST/Sema -> exact QF_BV SMT-LIB (Z3)
       │  │                     │  ISO UB vs -fwrapv, C++26 P2900 pre/post/contract_assert, D-53 receipts
       │  └─────────────────────┘
       ▼
  ┌─────────────────────┐
  │ ir/                 │  Anvil SSA IR lowering (C++20 stackless coroutines, `[[assume]]` -> KIR
  │                     │  `assume`, C++26 contracts/reflection/`template for`, `libanvil_rt` 128-bit,
  │                     │  C11 atomics, VLAs, C-ABI, NRVO+RAII, vtables/thunks, multi-try Itanium EH)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ backend/kova/       │  Direct Kova Wave 14 KIR v0.1 emission (mem2reg stack_slots,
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
| **GCC `c-torture` Execute Suite** (`tools/run_c_torture`) | 64 torture tests (`tests/external/c_torture/`): bitfields, packed structs, C-ABI HFA/sret, Duff's device, 64-bit sparse switch, computed goto, `va_copy`, 12-arg spill, indirect variadic/struct-ret fn-ptrs, `__int128`/`_BitInt`, IEEE-754 NaN/signed-zero, VLAs, C11 atomics | **`64/64` (`100.0%`)** (`63/63` bit-exact vs `cc -O2` + C23 `_BitInt`) | Verified on all 4 CI platforms via pure-Taut `tools/run_c_torture`. |
| **GCC `g++.dg`-Style ISO C++ Suite** (`tools/run_gxx_dg`) | 64 ISO C++11–C++26 execute & negative-flag tests (`tests/external/gxx_dg/`): templates, SFINAE, concepts, ranges, coroutines, diamond virtual inheritance + `dynamic_cast`, multi-try Itanium EH/RAII unwind, C++23 deducing `this`/`mdspan`/`expected`/`[[assume]]`, C++26 contracts/pack-indexing/reflection/`template for`/`<execution>`, plus strict `-std=` negative controls | **`64/64` (`100.0%`)** (`49/49` host-supported tests bit-exact vs `c++ -O2`) | Verified on all 4 CI platforms via pure-Taut `tools/run_gxx_dg`. |
| **Upstream Unmodified [`zlib v1.3.1`](https://github.com/madler/zlib)** (zlib License) | 11 unmodified C translation units (7,073 LOC: `adler32`, `crc32`, `deflate`, `inflate`, `inffast`, `inftrees`, `trees`, `zutil`, `compress`, `uncompr` + harness) | **PASS (`== cc -O2`)** | Multi-TU compiled with `./anvil -std=c17 -O2`; bit-exact CRC-32/Adler-32/DEFLATE/streaming inflate vs `cc -O2` & 4-target cross-compile verified. |
| **Upstream Unmodified [`cJSON`](https://github.com/DaveGamble/cJSON)** (`6d9f2443`, MIT) | 3,512 LOC real open-source C JSON parser/printer (`cJSON.c` + driver, multi-TU) | **PASS (`== cc -O2`)** | Compiled unmodified with `./anvil -std=c17 -O2`; 100% bit-exact vs host `cc -O2`. |
| **C++20 `nlohmann`/`fmt`-Style Engine** (`rw06_cxx20_nlohmann_fmt_engine.cpp`) | Recursive JSON DOM parser/serializer + `consteval` format-string validator (`tests/external/cxx_realworld/`) | **PASS (`== c++ -std=c++20 -O2/-O3`)** | Compiled with `./anvil++ -std=c++20 -O2/-O3` (`3.32x–3.49x` faster compile & `0.75x–0.93x` faster runtime than Apple Clang 21.0!). |
| **Pure-Taut C Differential Fuzzer** (`tools/run_cfuzz`) | 60 deterministic multi-function randomized C17 programs (structs, arrays, loops, switches, bitwise/shift/ternary) | **`60/60` (`100%`)** | 100% bit-exact 64-bit FNV-1a checksum parity vs host `cc -O2` (or `-O0` vs `-O2` on Windows). |
| **Native C & C++ E2E Conformance** (`tools/run_e2e`) | 175 native tests: ISO C89–C23 (`__int128`/`_BitInt`, GNU/MSVC, Multi-TU, `zlib`, `cJSON`), ISO C++98–C++20 (coroutines, modules `.pcm`, concepts, `<=>`, NTTPs, `constexpr new`, `char8_t`, virtual inheritance, `__cxa_guard_*`, member pointers, RTTI, multi-try Itanium EH), **ISO C++23** (deducing `this`, `if consteval`, `operator[](i,j)`, `static operator()`/`[]`, `uz`/`zu`, `auto(x)`, `[[assume]]` -> KIR `assume`, `#elifdef`/`#warning`, `<expected>`/`<mdspan>`/`<print>`/`<flat_map>`/`<stacktrace>`), **ISO C++26** (P2900 contracts + `--verify-c` Z3 proof/refutation, `Ts...[I]`, `_`, `= delete("reason")`, user `static_assert`, `constexpr` structured bindings & packs, `^^T`/`[:r:]`/`template for`, `<execution>`), strict negative `-std=`/`-fno-*` gates, `--verify-c`, & 7 real-world workloads (`rw01`–`rw06`, `bench_gemm`) | **`175/175` (`100%`)** | Peak runner RSS `385.5 MiB` (`< 512 MiB` budget); all real-world C & C++ workloads verified bit-exact `== cc`/`c++ -O2`. |
| **Host System SDK Headers** | Real macOS Xcode SDK (`-isystem "$SDK/usr/include"` with `<stdio.h>`, `<stdlib.h>`, `<stdint.h>`, `<string.h>`) | **PASS** | Parses real host system headers natively alongside Architecture A built-in freestanding headers. |

> **Scope Honesty**: Anvil implements **Core ISO C89–C23** (`220/220 = 100%` on `c-testsuite`, `64/64 = 100%` on `c-torture`, compiles unmodified `zlib v1.3.1` & `cJSON`) and **Core ISO C++98–C++26** (`64/64 = 100%` on `g++.dg`, `175/175 = 100%` E2E, covering C++20 coroutines/modules/concepts/`<=>`, C++23 deducing `this`/`if consteval`/multi-dim `operator[]`/`[[assume]]`/`<expected>`/`<mdspan>`/`<print>`/`<flat_map>`, and finalized C++26 P2900 contracts, P2662 pack indexing, P2169 `_`, P2996 static reflection + P1306 `template for`, P2300 `<execution>`, plus 32 built-in Core STL headers). Full unmodified upstream `libc++`/`libstdc++` STL self-compilation, `sqlite3.c` amalgamation, and TBAA/LTO/PGO optimization passes are scheduled for M7 — see [`docs/ROADMAP.md`](docs/ROADMAP.md).

---

## Pre-Optimization C Verification (`anvil --verify-c`)

Optimizing C compilers routinely erase undefined behavior before downstream analyzers ever see the IR. Anvil's `--verify-c` mode translates directly from Anvil's **pre-optimization typed C AST & Sema** into exact bit-accurate `QF_BV` SMT-LIB (`z3`), preserving `LangOptions` (`-fwrapv` vs ISO C signed overflow UB) and target integer widths (`LP64` vs `LLP64`):

```c
// tests/verify_c/pick.c
int pick(int a, int b) {
    return a + 1 > a ? (a <= b ? a : b) : a;
}
```

1. **Default ISO C (`-std=c17`, signed overflow is UB)** — catches `a + 1` overflow BEFORE any optimizer can fold `a + 1 > a` to `1`:
   ```bash
   $ ./anvil --verify-c -std=c17 --fn pick tests/verify_c/pick.c
   anvil --verify-c [tests/verify_c/pick.c] (target=arm64-apple-darwin, wrapv=false, solver=z3-QF_BV, pre-opt AST/Sema)
     REFUTED     pick (ub_signed_overflow) at tests/verify_c/pick.c:2:11: pre-optimization signed 32-bit overflow in `+` [witness: a=2147483647, b=0]
   Summary: proved=0, refuted=1, unknown=0, unsupported=0
   ```
2. **Wraparound Semantics (`-fwrapv`) + Functional Contract** — models two's-complement wraparound and refutes `result <= a && result <= b` with a concrete counterexample (universally characterized across all `2^64` inputs in `AnvilMetatheory.verify_c_pick_fwrapv_universal_soundness`):
   ```bash
   $ ./anvil --verify-c -std=c17 -fwrapv --fn pick --contract "result <= a && result <= b" tests/verify_c/pick.c
     REFUTED     pick (contract_violation) at tests/verify_c/pick.c:1:1: contract `result <= a && result <= b` refuted by concrete counterexample [witness: a=2147483647, b=-2147483393 -> result=2147483647]
   ```
3. **Clean Pure-C Integer Functions (`tests/verify_c/clean_int_suite.c`)** — **16/16 PROVED** UB-free across the entire `QF_BV` domain. Unsupported constructs (pointers, floats, unbounded loops) **fail closed** as `UNSUPPORTED` with transparent `--json` receipts listing explicit `trust_boundaries`.

---

## Benchmarks: Anvil vs Apple Clang 21.0 (Honest Measured Results)

Measured natively on **macOS ARM64 (Apple Silicon)** using Anvil's pure-Taut benchmark harness (`tools/bench/main.taut`, zero Python): **3-build median compile time**, **5-run median execution time**, **native binary size**, and **compiler peak RSS** (`/usr/bin/time -l`), with **mandatory 100% bit-for-bit stdout checksum equality** across all **14 comparisons** (`-O2` & `-O3`):

- **Anvil**: `anvil 0.1.0 (Taut + Kova Wave 14 native Mach-O backend, zero LLVM)`
- **Host Compiler**: `Apple clang version 21.0.0 (clang-2100.3.34.2)`

### `-O2` Comparison

| Workload | Anvil Compile (ms) | Clang Compile (ms) | Compile Speedup | Anvil Run Med (ms) | Clang Run Med (ms) | Runtime Ratio | Anvil Size (KB) | Clang Size (KB) | Anvil RSS (MiB) | Clang RSS (MiB) | Checksum |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `rw01_deflate` (RFC 1951 LZ77+Huffman) | **28.3** | 82.9 | **2.93x** | 2.34 | **2.32** | 1.01x | 36.4 | **33.3** | **25.3** | 44.0 | BIT-EXACT |
| `rw02_json` (RFC 8259 JSON DOM) | **36.6** | 83.5 | **2.28x** | **2.25** | 2.29 | **0.98x** | 36.4 | **33.1** | **28.2** | 44.1 | BIT-EXACT |
| `rw03_crypto` (SHA-256 + ChaCha20 + Poly1305) | **31.1** | 91.9 | **2.96x** | **2.15** | 2.35 | **0.92x** | 36.4 | **33.0** | **28.1** | 44.7 | BIT-EXACT |
| `rw04_cxx17_ecs` (C++17 ECS + MI/RTTI/EH) | **59.8** | 93.8 | **1.57x** | **2.37** | 2.56 | **0.93x** | 57.9 | **36.2** | **38.4** | 52.4 | BIT-EXACT |
| `rw05_cxx20_query` (C++20 Concepts/`<=>`/Mini-STL) | **104.4** | 419.7 | **4.02x** | 2.35 | **2.10** | 1.12x | 111.8 | **54.9** | **80.3** | 114.7 | BIT-EXACT |
| `rw06_cxx20_json_fmt` (C++20 JSON DOM + `consteval` fmt) | **113.7** | 396.8 | **3.49x** | **2.24** | 3.01 | **0.75x** | 100.0 | **38.6** | **78.7** | 107.3 | BIT-EXACT |
| `bench_gemm` (96x96 GEMM + Heapsort + FSM) | **24.2** | 83.4 | **3.44x** | 27.95 | **20.50** | 1.36x | 36.4 | **32.9** | **17.6** | 44.2 | BIT-EXACT |

### `-O3` Comparison

| Workload | Anvil Compile (ms) | Clang Compile (ms) | Compile Speedup | Anvil Run Med (ms) | Clang Run Med (ms) | Runtime Ratio | Anvil Size (KB) | Clang Size (KB) | Anvil RSS (MiB) | Clang RSS (MiB) | Checksum |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `rw01_deflate` | **32.2** | 90.3 | **2.81x** | 2.85 | **2.72** | 1.05x | 36.4 | **33.3** | **25.4** | 44.2 | BIT-EXACT |
| `rw02_json` | **37.4** | 82.6 | **2.21x** | **2.44** | 2.51 | **0.97x** | 36.4 | **33.1** | **28.1** | 44.0 | BIT-EXACT |
| `rw03_crypto` | **31.5** | 111.7 | **3.55x** | **2.62** | 2.76 | **0.95x** | 36.4 | **33.0** | **28.0** | 45.8 | BIT-EXACT |
| `rw04_cxx17_ecs` | **65.7** | 99.4 | **1.51x** | 2.49 | **2.45** | 1.02x | 74.0 | **36.2** | **38.5** | 52.6 | BIT-EXACT |
| `rw05_cxx20_query` | **110.4** | 441.8 | **4.00x** | 2.74 | **2.23** | 1.23x | 111.8 | **54.9** | **80.5** | 114.8 | BIT-EXACT |
| `rw06_cxx20_json_fmt` | **124.5** | 413.3 | **3.32x** | **2.14** | 2.30 | **0.93x** | 116.1 | **37.8** | **79.6** | 107.0 | BIT-EXACT |
| `bench_gemm` | **24.0** | 79.8 | **3.32x** | **20.37** | 20.54 | **0.99x** | 36.4 | **32.9** | **17.6** | 43.6 | BIT-EXACT |

**Honest Takeaways**:
- **Where Anvil wins**: **1.51x–4.02x faster compile times** across all 7 C & C++ workloads (`14/14` bit-exact, zero `ld`/`codesign` fork), **26%–60% lower compiler peak RSS** (`17.6–80.5 MiB` vs `43.6–114.8 MiB`), and **faster `-O3` runtime than Apple Clang 21.0 on 4 of 7 workloads** including **`bench_gemm -O3` (`0.99x`: `20.37 ms` vs `20.54 ms`)**, **`rw06_cxx20_json_fmt` (`0.93x` at `-O3`, `0.75x` at `-O2`)**, **`rw03_crypto` (`0.95x`)**, and **`rw02_json` (`0.97x`)**!
- **Where Clang/LLVM still wins**: On `rw05_cxx20_query` (`1.12x–1.23x`), `bench_gemm -O2` (`1.36x`), and C++ binary sizes (`58–116 KB` vs Clang's `36–55 KB`). Closing the remaining gaps via TBAA/devirt/LTO/PGO is our M7 target ([`docs/ROADMAP.md`](docs/ROADMAP.md)).

---

## Standard & CLI Flag Switch Matrix

Anvil ships as **`anvil`** (ISO C driver) and **`anvil++`** (ISO C++ driver; symlink/copy of the same binary):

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

Anvil embeds ISO freestanding headers (`preproc/headers.taut`) and **32 Core C++98–C++26 STL headers** (`preproc/cxx_headers.taut`, `preproc/cxx_headers_m5.taut`, `preproc/cxx_headers_m6.taut`) directly in the compiler binary:
- **ISO C Freestanding**: `<stddef.h>`, `<stdint.h>`, `<stdbool.h>`, `<stdarg.h>`, `<stdalign.h>`, `<limits.h>`, `<float.h>`, `<iso646.h>`, `<stdckdint.h>`, `<stdatomic.h>`
- **ISO C Hosted Shims**: `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<math.h>`, `<ctype.h>`, `<assert.h>`, `<locale.h>`, `<inttypes.h>`, `<errno.h>`, `<wchar.h>`, `<sys/types.h>`, `<fcntl.h>`, `<unistd.h>`, `<io.h>` (plus `<cstdio>`, `<cstdlib>`, `<cstring>`, `<cstddef>`, `<cstdint>`, `<climits>`, `<cfloat>`, `<cstdarg>`, `<cassert>`, `<cmath>`)
- **Core C++98–C++26 STL**: `<new>`, `<typeinfo>`, `<utility>` (`std::unreachable`, `std::exchange`, `std::move`, `std::forward`), `<type_traits>` (backed by `__is_same`/`__is_base_of`/`__is_trivially_copyable`/`__is_convertible`/`__is_constructible`), `<exception>`, `<stdexcept>`, `<compare>`, `<concepts>`, `<coroutine>`, `<optional>`, `<expected>`, `<mdspan>`, `<print>`, `<flat_map>`, `<stacktrace>`, `<meta>`, `<execution>`, `<string>`, `<string_view>`, `<span>`, `<array>`, `<memory>`, `<vector>`, `<map>`, `<unordered_map>`, `<tuple>`, `<variant>`, `<functional>`, `<algorithm>`, `<numeric>`, `<ranges>`, `<format>`, `<atomic>`, `<mutex>`, `<thread>` (strictly gated by `-std=` and disabled cleanly under `-nostdinc++`).

---

## 3-Tier Direct-Production Formal Verification (`0 sorry`) & Source Token-Hash Pinning

| Tier / Gate | Tool / Target | Verified Properties | Status |
|---|---|---|---|
| **Tier 1 (SMT Static Proofs)** | `taut check --strict-overflow` on `spec/`, `layout/`, `options/` + full workspace check across 5 targets | Zero integer overflow, bounds safety, division safety, alignment, Itanium vtable/vbase/memptr/RTTI, coroutine frame/state, `_BitInt(1..128)`, `.pcm` BMI, C++23/26 feature gates, contracts, pack indexing, `mdspan` bounds, and reflection kind tag across **4,080+ compiler proofs** (`spec`, `layout`, `options`, `abi` checkfree) | **PASS** |
| **Tier 2 (Model Checking)** | `taut modelcheck proofs/protocols.taut` | **5 compiler protocols / 10 exhaustive & fault-injection models**: Preprocessor hide-set anti-recursion, `#pragma pack` stack, Multi-TU tentative/weak/strong linkage, C11 `_Atomic` CAS loop, and C++ RAII exception-unwinding LIFO destructor discipline | **PASS** |
| **Tier 3 (Direct-Production Lean 4)** | `taut run tools/verify_lean4/main.taut --backend kova` | **105/105** certificates exported **DIRECTLY from live production `spec/anvil_spec.taut`** (zero detached mirror copies!) -> `taut verify-proofs --solver lean4` + **69/69** universal theorems in [`proofs/lean4/AnvilMetatheory.lean`](proofs/lean4/AnvilMetatheory.lean) (incl. C++23/C++26 feature-gate monotonicity, P2900 contract semantics, P2662 pack-index bounds, nonlinear 2D `std::mdspan` bounds & injectivity, P2996 reflection kind-tag roundtrip, C++20 coroutine header/state, `_BitInt(1..128)`, `.pcm`, `<=>`, Study §05 UB/`-fwrapv`) — **174 total Lean 4 proofs, `0 sorry`**, standard axioms only | **PASS** |
| **Production-to-Proof Pinning** | `./build/check_pins && ./build/check_pins --self-test` ([`verify/pins.txt`](verify/pins.txt)) | **54/54** modeled production `.taut` functions pinned via comment/whitespace-insensitive 62-bit dual-prime token hashes; `--self-test` verifies 1-token drift fails closed | **PASS** |

---

## Platform Support

| Target | Data Model | Calling Convention | Object Format | CI Status |
|---|---|---|---|---|
| **macOS ARM64** (`darwin-arm64`) | LP64 | AAPCS64 | Mach-O (`kova exe --dynamic`, zero `cc`/`ld`) | `macos-15` |
| **Linux x86_64** (`linux-x86_64`) | LP64 | System V AMD64 | ELF64 (+ 174 Direct-Production Lean 4 proofs) | `ubuntu-24.04` |
| **Linux AArch64** (`linux-arm64`) | LP64 | AAPCS64 | ELF64 | `ubuntu-24.04-arm` |
| **Windows x86_64** (`windows-x86_64`) | LLP64 (`sizeof(long) == 4`) | Win64 | PE-COFF | `windows-2025` |
| Cross-compile targets (`-c --target=...`) | LP64 / LLP64 / ILP32 | AAPCS64 / SysV / Win64 / RV64 / Wasm32 | `darwin-arm64`, `darwin-amd64`, `linux-amd64`, `linux-arm64`, `windows-amd64`, `windows-arm64`, `linux-riscv64`, `wasm32`, `arm32` | Verified |

---

## Quickstart

### Prerequisites
- [Taut](https://github.com/taut-lang/taut) (`taut >= 0.6.1`) & [Kova](https://github.com/taut-lang/kova) (`kova`, `libkova` ABI `>= 710`)
- `z3` (for Tier-1/Tier-2 verification & `--verify-c`), and optionally `lean` (for Tier-3 Lean 4 audits)

### Build `anvil` & `anvil++`

```bash
taut build cmd/anvil/main.taut --backend kova --opt O2 -o anvil
ln -sf anvil anvil++
./anvil --version
```

### Compile, Verify & Benchmark

```bash
# Strict ISO C89 / C23 / Core C++20 native compilation
./anvil -std=c89 -pedantic-errors -O2 tests/c_conformance/01_c89_core.c -o /tmp/c89 && /tmp/c89
./anvil -std=c23 -O2 tests/c_conformance/05_c23_features.c -o /tmp/c23 && /tmp/c23
./anvil++ -std=c++20 -O2 tests/cxx_realworld/rw05_cxx20_concepts_ranges_parser.cpp -o /tmp/rw05 && /tmp/rw05

# Compile unmodified upstream MIT cJSON (3,512 LOC) multi-TU
./anvil -std=c17 -O2 tests/external/cjson/cJSON.c tests/external/cjson/test_cjson_driver.c -o /tmp/cjson && /tmp/cjson

# Pre-optimization formal C verification (--verify-c)
./anvil --verify-c -std=c17 --fn pick tests/verify_c/pick.c
./anvil --verify-c -std=c17 -fwrapv --fn pick --contract "result <= a && result <= b" tests/verify_c/pick.c
./anvil --verify-c -std=c17 tests/verify_c/clean_int_suite.c

# Run all verification, conformance, fuzzing & benchmark suites (100% Pure Taut)
taut modelcheck proofs/protocols.taut
taut run tools/verify_lean4/main.taut --backend kova
taut test tests/unit_test.taut --backend kova && taut test tests/unit_test.taut --backend aot
taut build tools/check_pins/main.taut --backend kova --opt O2 -o build/check_pins && ./build/check_pins && ./build/check_pins --self-test
taut build tools/run_e2e/main.taut --backend kova --opt O2 -o build/run_e2e && ./build/run_e2e
taut build tools/run_gxx_dg/main.taut --backend kova --opt O2 -o build/run_gxx_dg && ./build/run_gxx_dg --anvilxx ./anvil++
taut build tools/run_c_testsuite/main.taut --backend kova --opt O2 -o build/run_c_testsuite && ./build/run_c_testsuite --min-pass 220
taut build tools/run_c_torture/main.taut --backend kova --opt O2 -o build/run_c_torture && ./build/run_c_torture
taut build tools/run_cfuzz/main.taut --backend kova --opt O2 -o build/run_cfuzz && ./build/run_cfuzz
taut build tools/bench/main.taut --backend kova --opt O2 -o build/bench && ./build/bench
```

---

## Roadmap

See [`docs/ROADMAP.md`](docs/ROADMAP.md) for the complete M0–M7 North Star roadmap (all finalized ISO C89–C23 & C++98–C++26 standards with strict flag gating, `libanvil_rt` + self-compiling upstream Apache-2.0 `libc++`/`libc++abi`/`libunwind`, GCC `c-torture`/`g++.dg` + `sqlite3.c`/`zlib`/`nlohmann/json`/`fmt`, and beating Clang/LLVM in both compile speed & runtime performance).

---

## License

Apache License 2.0 — see [LICENSE](LICENSE).
