# Anvil — Formally Verified Standalone ISO C & C++ Compiler

[![CI](https://github.com/taut-lang/anvil/actions/workflows/ci.yml/badge.svg)](https://github.com/taut-lang/anvil/actions/workflows/ci.yml)
[![License: Apache-2.0](https://img.shields.io/badge/License-Apache--2.0-blue.svg)](LICENSE)
[![Language: 100% Pure Taut](https://img.shields.io/badge/Written%20in-100%25%20Pure%20Taut%20%2B%20Kova-0d9488.svg)](https://github.com/taut-lang/taut)
[![LLVM: Zero](https://img.shields.io/badge/LLVM%20Dependencies-ZERO-16a34a.svg)](#architecture)

**Anvil** (`anvil` & `anvil++`) is a standalone, formally verified **Core ISO C (C89–C23)** and **Core ISO C++ (C++98–C++17, with C++20–C++26 standard switches)** compiler written in **100% Pure Taut + Kova** — with **zero `.c`/`.cpp`/`.py` compiler/tooling source files** and **zero LLVM dependencies**.

---

## Why Anvil?

Modern C/C++ toolchains bundle tens of millions of lines of unverified C++ code, fragile flag side-channels, and multi-gigabyte LLVM dependencies. Anvil explores a different point in the design space:

- **100% Pure Taut + Kova**: Every phase — CLI flag parsing, 8-phase preprocessor, target data-model layout & C-ABI classifier, lexer, parser, semantic checker, pre-optimization C verifier (`--verify-c`), SSA IR lowerer, Itanium `_Z` mangler, Kova KIR code generator, and all test/benchmark/audit runners — is written in verified Pure Taut (`<= 1,500` LOC per file) and compiles directly to native Mach-O / ELF64 / PE-COFF via [Kova](https://github.com/taut-lang/kova).
- **Single Immutable `LangOptions` Truth**: Every standard (`c89`..`c2y`, `gnu89`..`gnu2y`, `c++98`..`c++26`, `gnu++98`..`gnu++26`) and semantic/diagnostic switch (`-pedantic-errors`, `-fwrapv`, `-fsanitize=undefined`, `-funsigned-char`, `-fshort-enums`, `-fno-exceptions`, `-fno-rtti`, `-ffreestanding`) is parsed once into one immutable record whose monotonicity invariants are machine-checked by SMT + Lean 4.
- **Pre-Optimization C Verification (`anvil --verify-c`)**: Encodes pure-C integer functions directly from Anvil's typed AST/Sema into exact `QF_BV` SMT-LIB **before** any optimizer can erase undefined behavior — catching bugs like `a + 1 > a` under ISO C signed-overflow semantics AND modeling `-fwrapv` wraparound accurately with concrete runnable counterexamples and explicit D-53 trust boundaries.
- **3-Tier Formal Verification (`0 sorry`) + Marmot-Style Token-Hash Pinning**: Static SMT bounds/overflow proofs (`taut check --strict-overflow`), exhaustive protocol model checking with negative fault controls (`taut modelcheck`), **120 machine-checked Lean 4 proofs (`0 sorry`)**, and **25 production-to-proof token-hash pins** (`verify/pins.txt`) that fail closed on 1-token source drift.
- **Fast, Low-RSS Native Compilation**: On macOS ARM64, `anvil` compiles C/C++ straight to a signed, runnable native Mach-O executable via `kova exe` (zero `cc`/`ld`/`codesign`) **1.36x–1.90x faster** than Apple Clang 21.0 while using **15%–26% less compiler peak RSS** (`~36–39 MiB` vs `~44–52 MiB`).

---

## Architecture

```
  C / C++ Source (.c / .cc / .cpp)
           │
           ▼
  ┌─────────────────────┐
  │ options/            │  Canonical immutable LangOptions + CLI matrix + Predefined macros + DiagBag
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ preproc/            │  8-phase ISO preprocessor (trigraphs, splicing, comments, digraphs,
  │                     │  hide-set blue-paint, #, ##, __VA_OPT__, 64-bit #if, #embed, -M/-MM,
  │                     │  built-in freestanding headers + host SDK -isystem + #pragma once/pack)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ front/              │  ISO C89–C23 + Core C++98–C++17 lexer & parser (typedef disambiguation,
  │                     │  virtual inheritance, member pointers `.*`/`->*`, templates, lambdas,
  │                     │  range-for, structured bindings, `if constexpr`, fold exprs, EH)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐  ┌─────────────────────┐  ┌─────────────────────┐
  │ sema/               │◄─┤ layout/             │  │ abi/                │
  │ Overload, ADL,      │  │ Verified LP64/LLP64/│  │ Itanium C++ ABI     │
  │ SFINAE & partial    │  │ ILP32 struct/bitfd  │  │ `_Z` mangling,      │
  │ spec ordering,      │  │ & C-ABI classifier  │  │ verified `_ZTV`/    │
  │ `constexpr`, refs   │  │                     │  │ `_ZTI`/vbase/memptr │
  └────┬───────────┬────┘  └─────────────────────┘  └─────────────────────┘
       │           │
       │           ▼ (--verify-c: pre-optimization!)
       │  ┌─────────────────────┐
       │  │ verify_c/           │  Pre-opt typed C AST/Sema -> exact QF_BV SMT-LIB (Z3)
       │  │                     │  Preserves ISO UB vs -fwrapv, LP64/LLP64 widths, D-53 receipts
       │  └─────────────────────┘
       ▼
  ┌─────────────────────┐
  │ ir/                 │  Anvil SSA IR lowering (C11 atomics, VLAs, C-ABI split/sret,
  │                     │  C++ LIFO RAII dtors, primary/secondary/virtual-base vtables & thunks,
  │                     │  `__cxa_guard_*` static locals, Itanium §2.3 member pointers,
  │                     │  RTTI `typeid`/`dynamic_cast`, zero-cost Itanium EH `invoke`/
  │                     │  `landingpad`/`resume` with cross-frame RAII unwinding)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ backend/kova/       │  Direct Kova Wave 11 KIR v0.1 emission (mem2reg stack_slots,
  │                     │  Itanium LSDA `landingpad` + `resume`, in-process libkova ABI 710,
  │                     │  native Mach-O / ELF64 / PE-COFF — ZERO LLVM)
  └────────┬────────────┘
           ▼
  Native Executable / Object (.o, .obj) / Verified KIR (.kir) / Preprocessed (-E)
```

---

## External Compliance & Conformance

We report exact, transparent pass rates across external third-party test suites, real upstream C libraries, differential fuzzing, and our own conformance suite:

| Suite | Scope | Measured Result | Notes |
|---|---|---|---|
| **Official [`c-testsuite`](https://github.com/c-testsuite/c-testsuite)** (`5c727565`, MIT) | 220 external single-exec standard ISO C tests (`tests/external/c-testsuite/`) | **`217/220` (`98.6%`)** (`0` compile errors) | Verified via pure-Taut `tools/run_c_testsuite` (`-std=gnu17 -O2 -fcommon`). Remaining 3 failures are transparent runtime/stdout edge cases (`00189.c`, `00204.c`, `00216.c` — zero fudging). |
| **Upstream Unmodified [`cJSON`](https://github.com/DaveGamble/cJSON)** (`6d9f2443`, MIT) | 3,512 LOC real open-source C JSON parser/printer (`cJSON.c` + driver, multi-TU) | **PASS (`== cc -O2`)** | Compiled unmodified with `./anvil -std=c17 -O2`; 100% bit-exact vs host `cc -O2`. |
| **Pure-Taut C Differential Fuzzer** (`tools/run_cfuzz`) | 60 deterministic multi-function randomized C17 programs (structs, arrays, loops, switches, bitwise/shift/ternary) | **`60/60` (`100%`)** | 100% bit-exact 64-bit FNV-1a checksum parity vs host `cc -O2` (or `-O0` vs `-O2` on Windows). |
| **Native C & C++ E2E Conformance** (`tools/run_e2e`) | 106 native C89–C23, GNU/MSVC, Multi-TU, Core C++98–17 (incl. diamond virtual inheritance, `__cxa_guard_*`, member pointers `.*`/`->*`, SFINAE/partial-spec/ADL/`std::forward`), `--verify-c` & 5 real-world/benchmark workloads | **`106/106` (`100%`)** | Peak runner RSS `~97 MiB` (`< 512 MiB` budget); all real-world workloads verified `== cc`/`c++ -O2`. |
| **Host System SDK Headers** | Real macOS Xcode SDK (`-isystem "$SDK/usr/include"` with `<stdio.h>`, `<stdlib.h>`, `<stdint.h>`, `<string.h>`) | **PASS** | Parses real host system headers natively alongside Architecture A built-in freestanding headers. |

> **Scope Honesty**: Anvil implements **Core ISO C89–C23** (`98.6%` on `c-testsuite`, compiles unmodified `cJSON`) and **Core ISO C++98–C++17** with built-in freestanding C++ headers (`<new>`, `<typeinfo>`, `<utility>`, `<type_traits>`, `<exception>`, `<cstdio>`, `<cstdlib>`, `<cstring>`, `<cstddef>`, `<cstdint>`). Full upstream `libc++`/`libstdc++` STL headers and C++20–26 coroutines/modules/concepts runtime are NOT yet implemented and remain planned for M4+.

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
2. **Wraparound Semantics (`-fwrapv`) + Functional Contract** — models two's-complement wraparound and refutes `result <= a && result <= b` with a concrete counterexample:
   ```bash
   $ ./anvil --verify-c -std=c17 -fwrapv --fn pick --contract "result <= a && result <= b" tests/verify_c/pick.c
     REFUTED     pick (contract_violation) at tests/verify_c/pick.c:1:1: contract `result <= a && result <= b` refuted by concrete counterexample [witness: a=2147483647, b=-2147483393 -> result=2147483647]
   ```
3. **Clean Pure-C Integer Functions (`tests/verify_c/clean_int_suite.c`)** — **16/16 PROVED** UB-free across the entire `QF_BV` domain (including `c_abs_safe`, `c_midpoint_safe`, `c_safe_div`, and functional contracts on `c_clamp`). Unsupported constructs (pointers, floats, unbounded loops) **fail closed** as `UNSUPPORTED` with transparent `--json` receipts listing explicit `trust_boundaries`.

---

## Benchmarks: Anvil vs Apple Clang 21.0 (Honest Measured Results)

Measured natively on **macOS ARM64 (Apple Silicon)** using Anvil's pure-Taut benchmark harness (`tools/bench/main.taut`, zero Python): **3-build median compile time**, **5-run median execution time**, **native binary size**, and **compiler peak RSS** (`/usr/bin/time -l`), with **mandatory 100% bit-for-bit stdout checksum equality** across all 10 comparisons (`-O2` & `-O3`):

- **Anvil**: `anvil 0.1.0 (Taut + Kova Wave 11 native Mach-O backend, zero LLVM)`
- **Host Compiler**: `Apple clang version 21.0.0 (clang-2100.3.34.2)`

### `-O2` Comparison

| Workload | Anvil Compile (ms) | Clang Compile (ms) | Compile Speedup | Anvil Run Med (ms) | Clang Run Med (ms) | Runtime Ratio | Anvil Size (KB) | Clang Size (KB) | Anvil RSS (MiB) | Clang RSS (MiB) | Checksum |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `rw01_deflate` (RFC 1951 LZ77+Huffman) | **58.3** | 78.9 | **1.36x** | 2.67 | **2.22** | 1.21x | 49.8 | **33.3** | **36.6** | 43.9 | BIT-EXACT |
| `rw02_json` (RFC 8259 JSON DOM) | **55.3** | 80.8 | **1.46x** | **2.10** | 2.11 | 1.00x | 82.1 | **33.1** | **36.4** | 43.9 | BIT-EXACT |
| `rw03_crypto` (SHA-256 + ChaCha20 + Poly1305) | **53.0** | 94.0 | **1.77x** | 2.24 | **2.20** | 1.02x | 49.8 | **33.0** | **36.4** | 44.7 | BIT-EXACT |
| `rw04_cxx17_ecs` (C++17 ECS + MI/RTTI/EH) | **54.7** | 97.5 | **1.78x** | 3.00 | **2.25** | 1.33x | 73.6 | **36.2** | **38.4** | 52.2 | BIT-EXACT |
| `bench_gemm` (96x96 GEMM + Heapsort + FSM) | **48.5** | 84.9 | **1.75x** | 125.00 | **20.87** | 5.99x | 484.9 | **32.9** | **37.0** | 43.6 | BIT-EXACT |

### `-O3` Comparison

| Workload | Anvil Compile (ms) | Clang Compile (ms) | Compile Speedup | Anvil Run Med (ms) | Clang Run Med (ms) | Runtime Ratio | Anvil Size (KB) | Clang Size (KB) | Anvil RSS (MiB) | Clang RSS (MiB) | Checksum |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `rw01_deflate` | **57.6** | 93.9 | **1.63x** | 3.55 | **2.52** | 1.41x | 49.8 | **33.3** | **36.6** | 44.2 | BIT-EXACT |
| `rw02_json` | **58.1** | 81.7 | **1.41x** | **2.11** | 2.23 | 0.95x | 82.1 | **33.1** | **36.5** | 44.1 | BIT-EXACT |
| `rw03_crypto` | **55.2** | 105.1 | **1.90x** | **2.16** | 2.24 | 0.97x | 49.8 | **33.0** | **36.6** | 46.0 | BIT-EXACT |
| `rw04_cxx17_ecs` | **54.4** | 92.3 | **1.70x** | **2.17** | 2.24 | 0.96x | 73.6 | **36.2** | **38.7** | 52.4 | BIT-EXACT |
| `bench_gemm` | **48.7** | 78.8 | **1.62x** | 124.02 | **20.42** | 6.07x | 484.9 | **32.9** | **37.2** | 43.7 | BIT-EXACT |

**Honest Takeaways**:
- **Where Anvil wins**: **1.36x–1.90x faster compile times** (including full native Mach-O linking & code-signing in-process with zero `ld`/`codesign` fork) and **15%–26% lower compiler peak RSS** than Apple Clang 21.0 across every workload.
- **Where Clang/LLVM wins**: On compute-bound tight inner loops (`bench_gemm`), Clang's LLVM auto-vectorizer (NEON SIMD + FMA + unrolling) runs **~6.0x faster** than Anvil+Kova's scalar codegen (`20.4 ms` vs `124.0 ms`), and Clang emits smaller binaries (`33 KB` vs Anvil's `485 KB` on `bench_gemm`, because Anvil currently emits large static zero-initialized arrays in `.data` rather than zero-fill `.bss` — a straightforward upcoming optimization).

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
| **Semantics & Dialects** | `-fexceptions`/`-fno-exceptions`, `-frtti`/`-fno-rtti`, `-ffreestanding`/`-fhosted`, `-fwrapv`/`-ftrapv`, `-fno-strict-aliasing`, `-fsigned-char`/`-funsigned-char`, `-fshort-enums`, `-fgnu-keywords`/`-fno-gnu-keywords`, `-fms-extensions`/`-fms-compatibility`, `-ftrigraphs`/`-fno-trigraphs`, `-fcoroutines`, `-fmodules` |
| **Pre-Opt Verification** | `--verify-c`, `--fn <name>`, `--contract <expr>`, `--json` |
| **Preprocessor & Deps** | `-E`, `-I`, `-isystem`, `-iquote`, `-idirafter`, `-D`, `-U`, `-include`, `-nostdinc`, `-nostdinc++`, `-M`, `-MM`, `-MD`, `-MMD`, `-MF`, `-MT` |
| **Pipeline, Codegen & Link** | `-S` (`.kir`), `-c` (`.o`/`.obj`), `-o`, `-O0`/`-O1`/`-O2`/`-O3`/`-Os`/`-Oz`, `-g`/`-gdwarf-5`, `-fPIC`/`-fPIE`, `-fvisibility=default\|hidden`, `-fcommon`/`-fno-common`, `-pthread`, `-fsanitize=undefined`, `--verify` (`kova check --mode=strict`), `--emit-kir`, `--target`/`-target`, `-L`, `-l`, `-Wl,...`, `-shared`, `-static` |

### Built-in Freestanding & Hosted Headers (Architecture A)

Anvil embeds ISO freestanding headers directly in the compiler binary (`preproc/headers.taut`) so `-ffreestanding -nostdinc` compiles zero-SDK code out of the box:
`<stddef.h>`, `<stdint.h>`, `<stdbool.h>`, `<stdarg.h>`, `<stdalign.h>`, `<limits.h>`, `<float.h>`, `<iso646.h>`, `<stdckdint.h>`, `<stdatomic.h>` (plus C++ core freestanding headers `<new>`, `<typeinfo>`, `<utility>`, `<type_traits>`, `<exception>` and hosted C/C++ shims `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<math.h>`, `<ctype.h>`, `<assert.h>`, `<cstdio>`, `<cstdlib>`, `<cstring>`, `<cstddef>`, `<cstdint>`).

---

## 3-Tier Formal Verification (`0 sorry`) & Source Token-Hash Pinning

| Tier / Gate | Tool / Target | Verified Properties | Status |
|---|---|---|---|
| **Tier 1 (SMT Static Proofs)** | `taut check --strict-overflow` on `layout/`, `options/`, `proofs/` + full workspace check across 5 targets | Zero integer overflow, bounds safety, division safety, alignment & Itanium vtable/vbase/memptr/RTTI invariants across **3,224+ compiler proofs** (`layout`, `options`, `abi`, `proofs/anvil_lean_core.taut` checkfree) | **PASS** |
| **Tier 2 (Model Checking)** | `taut modelcheck proofs/protocols.taut` | **5 compiler protocols / 10 exhaustive & fault-injection models**: Preprocessor hide-set anti-recursion, `#pragma pack` stack, Multi-TU tentative/weak/strong linkage, C11 `_Atomic` CAS loop, and C++ RAII exception-unwinding LIFO destructor discipline | **PASS** |
| **Tier 3 (Lean 4 Machine-Checked)** | `taut run tools/verify_lean4/main.taut --backend kova` | **72/72** exported SMT certificates (`proofs/anvil_lean_core.taut` -> `taut verify-proofs --solver lean4`) + **48/48** audited theorems in [`proofs/lean4/AnvilMetatheory.lean`](proofs/lean4/AnvilMetatheory.lean) (incl. virtual-base negative vtable slots, Itanium §2.3 member-pointer LSB invertibility, C++11 reference-collapsing lattice, `__cxa_guard` once-absorption, and Study §05 ISO UB vs `-fwrapv` separation) — **120 total Lean 4 proofs, `0 sorry`**, standard axioms only | **PASS** |
| **Production-to-Proof Pinning** | `./build/check_pins && ./build/check_pins --self-test` ([`verify/pins.txt`](verify/pins.txt)) | **25/25** modeled production `.taut` functions pinned via comment/whitespace-insensitive 62-bit dual-prime token hashes; `--self-test` verifies 1-token drift fails closed | **PASS** |

---

## Platform Support

| Target | Data Model | Calling Convention | Object Format | CI Status |
|---|---|---|---|---|
| **macOS ARM64** (`darwin-arm64`) | LP64 | AAPCS64 | Mach-O (`kova exe --dynamic`, zero `cc`/`ld`) | `macos-15` |
| **Linux x86_64** (`linux-x86_64`) | LP64 | System V AMD64 | ELF64 (+ 120 Lean 4 Tier-3 proofs) | `ubuntu-24.04` |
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
# Strict ISO C89 / C23 / Core C++17 native compilation
./anvil -std=c89 -pedantic-errors -O2 tests/c_conformance/01_c89_core.c -o /tmp/c89 && /tmp/c89
./anvil -std=c23 -O2 tests/c_conformance/05_c23_features.c -o /tmp/c23 && /tmp/c23
./anvil++ -std=c++17 -O2 tests/cxx_conformance/34_cxx_virtual_inherit_diamond.cpp -o /tmp/vi && /tmp/vi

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
taut build tools/run_c_testsuite/main.taut --backend kova --opt O2 -o build/run_c_testsuite && ./build/run_c_testsuite --min-pass 210
taut build tools/run_cfuzz/main.taut --backend kova --opt O2 -o build/run_cfuzz && ./build/run_cfuzz
taut build tools/bench/main.taut --backend kova --opt O2 -o build/bench && ./build/bench
```

---

## Roadmap

- **M0 (Completed)**: Canonical `LangOptions` (32 C/C++ standards & full CLI switch matrix), 8-phase preprocessor, formally verified target layout & C-ABI classifier, Core ISO C89–C23 + C++20 entry, 3-tier formal verification, 33 native E2E tests, 4-platform CI.
- **M1 (Completed)**: Nested designated initializers, static/local compound literals, VLAs, C11 `<stdatomic.h>` native hardware atomics, `_Thread_local`, GNU & MSVC dialects, multi-TU linking, 3 real-world pure-C workloads (`rw01`–`rw03` bit-exact vs `cc -O2`).
- **M2 (Completed)**: Core C++98–C++17 (classes, RAII LIFO dtors, single/multiple inheritance, `virtual`/`override`/`final`, templates/variadics/fold exprs, lambdas, range-for, structured bindings, Itanium `_ZTV`/`_ZTI`/`_ZThn` & zero-cost Kova LSDA exceptions), real-world C++17 ECS workload (`rw04`).
- **M3 (Current — External Compliance, Pre-Opt `--verify-c`, Real C++ Core Upgrades, Benchmarks & Source Pinning)**:
  - Vendored official 220-test **`c-testsuite`** reaching **`217/220` (`98.6%`, `0` compile errors)**, compiled unmodified upstream **MIT `cJSON`** (3,512 LOC) bit-exact vs `cc -O2`, verified real host macOS SDK headers, and added a 60-seed pure-Taut C differential fuzzer (`60/60 == cc -O2`)
  - Real C++98–17 core completeness upgrades: **diamond virtual inheritance** (C1/C2 ctors, D1/D2 dtors, dynamic `vptr[-3]` vbase offsets & thunks), **thread-safe static local guards** (`__cxa_guard_acquire`/`release` + Win64 lock-free `atomic_cas`), **Itanium §2.3 pointers to data & virtual member functions** (`T C::*`, `R (C::*)(Args...)`, `.*`/`->*`), and **SFINAE / partial specialization ordering / ADL / `std::forward` reference collapsing** — all verified bit-exact vs `c++ -std=c++17 -O2`
  - **`anvil --verify-c`** pre-optimization pure-C `QF_BV` verifier catching UB before optimization (`pick.c` ISO C vs `-fwrapv` + 16/16 clean integer proofs + D-53 JSON trust boundaries)
  - Pure-Taut **Anvil vs Apple Clang 21.0 benchmark suite** (`tools/bench`), **25 Marmot-style production-to-proof token-hash pins** (`verify/pins.txt`), and **120 Lean 4 proofs (`0 sorry`)**
- **M4 (Planned)**: Zero-fill `.bss` emission for large static arrays, Kova SIMD/loop-optimization lowering to close the compute-loop runtime gap vs Clang, C++20 concepts/coroutines/modules, full `libc++` header compatibility, and expanded `--verify-c` array/loop invariants.

---

## License

Apache License 2.0 — see [LICENSE](LICENSE).
