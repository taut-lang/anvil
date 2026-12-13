# Anvil — Formally Verified Standalone ISO C & C++ Compiler

[![CI](https://github.com/taut-lang/anvil/actions/workflows/ci.yml/badge.svg)](https://github.com/taut-lang/anvil/actions/workflows/ci.yml)
[![License: Apache-2.0](https://img.shields.io/badge/License-Apache--2.0-blue.svg)](LICENSE)
[![Language: 100% Pure Taut](https://img.shields.io/badge/Written%20in-100%25%20Pure%20Taut%20%2B%20Kova-0d9488.svg)](https://github.com/taut-lang/taut)
[![LLVM: Zero](https://img.shields.io/badge/LLVM%20Dependencies-ZERO-16a34a.svg)](#architecture)

**Anvil** (`anvil` & `anvil++`) is a standalone, formally verified **ISO C (C89–C23)** and **Core ISO C++ (C++98–C++20, with C++23–C++26 standard & feature switches)** compiler written in **100% Pure Taut + Kova** — with **zero `.c`/`.cpp`/`.py` compiler/tooling source files** and **zero LLVM dependencies**.

---

## Why Anvil?

Modern C/C++ toolchains bundle tens of millions of lines of unverified C++ code, fragile flag side-channels, and multi-gigabyte LLVM dependencies. Anvil explores a different point in the design space:

- **100% Pure Taut + Kova**: Every phase — CLI flag parsing, 8-phase preprocessor, production verified kernel (`spec/`), target data-model layout & C-ABI classifier, lexer, parser, semantic checker, pre-optimization C verifier (`--verify-c`), SSA IR lowerer, Itanium `_Z` mangler, Kova KIR code generator, and all test/benchmark/audit runners — is written in verified Pure Taut (`<= 1,500` LOC per file) and compiles directly to native Mach-O / ELF64 / PE-COFF via [Kova](https://github.com/taut-lang/kova).
- **Single Immutable `LangOptions` Truth & Strict Standard Isolation**: Every standard (`c89`..`c2y`, `gnu89`..`gnu2y`, `c++98`..`c++26`, `gnu++98`..`gnu++26`) and semantic/dialect switch (`-pedantic-errors`, `-fwrapv`, `-fsanitize=undefined`, `-funsigned-char`, `-fshort-enums`, `-fno-exceptions`, `-fno-rtti`, `-fno-concepts`, `-fno-coroutines`, `-fno-modules`, `-fcontracts`, `-freflection`, `-ffreestanding`) is parsed once into one immutable record so projects pinned to older standards (`-std=c89`, `-std=c++14`, `-std=c++17`) deterministically reject newer syntax.
- **Pre-Optimization C Verification (`anvil --verify-c`)**: Encodes pure-C integer functions directly from Anvil's typed AST/Sema into exact `QF_BV` SMT-LIB **before** any optimizer can erase undefined behavior — catching bugs like `a + 1 > a` under ISO C signed-overflow semantics AND modeling `-fwrapv` wraparound accurately with concrete runnable counterexamples and explicit D-53 trust boundaries.
- **Direct-Production 3-Tier Formal Verification (`0 sorry`) + Marmot-Style Token-Hash Pinning**: Static SMT bounds/overflow proofs (`taut check --strict-overflow`), exhaustive protocol model checking with negative fault controls (`taut modelcheck`), **128 machine-checked Lean 4 proofs (`0 sorry`)** — including **74 certificates exported directly from live production `spec/anvil_spec.taut`** (zero detached mirror copies!) + **54 universal metatheory theorems** — and **39 production-to-proof token-hash pins** (`verify/pins.txt`) that fail closed on 1-token source drift.
- **Fast, Low-RSS Native Compilation**: On macOS ARM64, `anvil` compiles C/C++ straight to a signed, runnable native Mach-O executable via `kova exe` (zero `cc`/`ld`/`codesign`) **1.42x–4.80x faster** than Apple Clang 21.0 while using **16%–40% less compiler peak RSS** (`~36–69 MiB` vs `~44–115 MiB`).

---

## Architecture

```
  C / C++ Source (.c / .cc / .cpp)
           │
           ▼
  ┌─────────────────────┐
  │ spec/               │  Live production verified kernels (alignment, bitfields, ABI, std lattice,
  │                     │  Itanium vtable/RTTI/vbase/memptr, atomics, ref-collapse, `<=>`, UB math)
  │                     │  -> exported DIRECTLY to Lean 4 (74/74 kernel certificates, 0 sorry)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ options/            │  Canonical immutable LangOptions + CLI matrix + Predefined macros + DiagBag
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ preproc/            │  8-phase ISO preprocessor (trigraphs, splicing, comments, digraphs,
  │                     │  hide-set blue-paint, #, ##, __VA_OPT__, 64-bit #if, #embed, -M/-MM,
  │                     │  built-in freestanding headers + 10 Core C++17/20 Mini-STL headers + host SDK)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ front/              │  ISO C89–C23 + Core C++98–C++20 lexer & parser (concepts, `requires`, `<=>`,
  │                     │  `consteval`/`constinit`, `using enum`, range-for init-stmt, CTAD,
  │                     │  virtual inheritance, member pointers `.*`/`->*`, templates, lambdas, EH)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐  ┌─────────────────────┐  ┌─────────────────────┐
  │ sema/               │◄─┤ layout/             │  │ abi/                │
  │ Concepts & requires │  │ Verified LP64/LLP64/│  │ Itanium C++ ABI     │
  │ subsumption, `<=>`  │  │ ILP32 struct/bitfd  │  │ `_Z` mangling (`ss`),│
  │ rewrite, CTAD, ADL, │  │ & C-ABI classifier  │  │ verified `_ZTV`/    │
  │ SFINAE, `consteval` │  │                     │  │ `_ZTI`/vbase/memptr │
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
  │                     │  defaulted memberwise `<=>`/`==`, LIFO RAII dtors, primary/secondary/
  │                     │  virtual-base vtables & thunks, `__cxa_guard_*`, member pointers,
  │                     │  RTTI, zero-cost Itanium EH `invoke`/`landingpad`/`resume`)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ backend/kova/       │  Direct Kova Wave 13 KIR v0.1 emission (mem2reg stack_slots,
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
| **Official [`c-testsuite`](https://github.com/c-testsuite/c-testsuite)** (`5c727565`, MIT) | 220 external single-exec standard ISO C tests (`tests/external/c-testsuite/`) | **`220/220` (`100.0%`)** (`0` compile errors, `0` runtime diffs) | Verified via pure-Taut `tools/run_c_testsuite --min-pass 220` (`-std=gnu17 -O2 -fcommon`), bit-exact against official `.c.expected` outputs. |
| **Upstream Unmodified [`cJSON`](https://github.com/DaveGamble/cJSON)** (`6d9f2443`, MIT) | 3,512 LOC real open-source C JSON parser/printer (`cJSON.c` + driver, multi-TU) | **PASS (`== cc -O2`)** | Compiled unmodified with `./anvil -std=c17 -O2`; 100% bit-exact vs host `cc -O2`. |
| **Pure-Taut C Differential Fuzzer** (`tools/run_cfuzz`) | 60 deterministic multi-function randomized C17 programs (structs, arrays, loops, switches, bitwise/shift/ternary) | **`60/60` (`100%`)** | 100% bit-exact 64-bit FNV-1a checksum parity vs host `cc -O2` (or `-O0` vs `-O2` on Windows). |
| **Native C & C++ E2E Conformance** (`tools/run_e2e`) | 120 native tests: ISO C89–C23, GNU/MSVC, Multi-TU, Core C++98–C++20 (concepts/`requires`, `<=>`, `consteval`/`constinit`, `using enum`, range-for init-stmt, CTAD, `inline` vars, 10 Mini-STL headers, diamond virtual inheritance, `__cxa_guard_*`, member pointers, SFINAE/ADL/`std::forward`, EH), strict negative `-std=`/`-fno-concepts` gates, `--verify-c`, & 6 real-world/benchmark workloads (`rw01`–`rw05`, `bench_gemm`) | **`120/120` (`100%`)** | Peak runner RSS well under `512 MiB` budget; all real-world C & C++20 workloads verified `== cc`/`c++ -O2`. |
| **Host System SDK Headers** | Real macOS Xcode SDK (`-isystem "$SDK/usr/include"` with `<stdio.h>`, `<stdlib.h>`, `<stdint.h>`, `<string.h>`) | **PASS** | Parses real host system headers natively alongside Architecture A built-in freestanding headers. |

> **Scope Honesty**: Anvil implements **Core ISO C89–C23** (`220/220 = 100%` on `c-testsuite`, compiles unmodified `cJSON`) and **Core ISO C++98–C++20** (concepts & `requires`-expressions, defaulted & custom `<=>`, `consteval`/`constinit`, `using enum`, C++20 designated initializers & range-for init-statements, C++17 CTAD/nested namespaces/`inline` variables, templates/variadics/SFINAE/ADL, lambdas, virtual inheritance, member pointers, RTTI, zero-cost Itanium EH, plus 10 built-in Core Mini-STL headers). Full upstream `libc++`/`libstdc++` STL headers, C++20 coroutines & modules, and C++23/C++26 features are NOT yet implemented and are scheduled for M5–M6 — see [`docs/ROADMAP.md`](docs/ROADMAP.md).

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

Measured natively on **macOS ARM64 (Apple Silicon)** using Anvil's pure-Taut benchmark harness (`tools/bench/main.taut`, zero Python): **3-build median compile time**, **5-run median execution time**, **native binary size**, and **compiler peak RSS** (`/usr/bin/time -l`), with **mandatory 100% bit-for-bit stdout checksum equality** across all **12 comparisons** (`-O2` & `-O3`):

- **Anvil**: `anvil 0.1.0 (Taut + Kova Wave 13 native Mach-O backend, zero LLVM)`
- **Host Compiler**: `Apple clang version 21.0.0 (clang-2100.3.34.2)`

### `-O2` Comparison

| Workload | Anvil Compile (ms) | Clang Compile (ms) | Compile Speedup | Anvil Run Med (ms) | Clang Run Med (ms) | Runtime Ratio | Anvil Size (KB) | Clang Size (KB) | Anvil RSS (MiB) | Clang RSS (MiB) | Checksum |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `rw01_deflate` (RFC 1951 LZ77+Huffman) | **55.2** | 83.2 | **1.51x** | **2.59** | 2.80 | **0.93x** | 49.8 | **33.3** | **36.4** | 43.8 | BIT-EXACT |
| `rw02_json` (RFC 8259 JSON DOM) | **59.6** | 84.4 | **1.42x** | 5.17 | **3.07** | 1.68x | 49.8 | **33.1** | **36.3** | 43.9 | BIT-EXACT |
| `rw03_crypto` (SHA-256 + ChaCha20 + Poly1305) | **57.7** | 94.3 | **1.63x** | 2.38 | **2.22** | 1.07x | 49.8 | **33.0** | **36.7** | 44.8 | BIT-EXACT |
| `rw04_cxx17_ecs` (C++17 ECS + MI/RTTI/EH) | **58.0** | 96.8 | **1.67x** | 4.16 | **2.35** | 1.77x | 57.5 | **36.2** | **38.4** | 52.3 | BIT-EXACT |
| `rw05_cxx20_query` (C++20 Concepts/`<=>`/Mini-STL) | **94.1** | 451.8 | **4.80x** | 2.85 | **2.32** | 1.23x | 111.1 | **54.9** | **69.4** | 114.5 | BIT-EXACT |
| `bench_gemm` (96x96 GEMM + Heapsort + FSM) | **48.4** | 80.6 | **1.67x** | 35.75 | **20.68** | 1.73x | 49.5 | **32.9** | **36.5** | 43.9 | BIT-EXACT |

### `-O3` Comparison

| Workload | Anvil Compile (ms) | Clang Compile (ms) | Compile Speedup | Anvil Run Med (ms) | Clang Run Med (ms) | Runtime Ratio | Anvil Size (KB) | Clang Size (KB) | Anvil RSS (MiB) | Clang RSS (MiB) | Checksum |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `rw01_deflate` | **56.0** | 231.5 | **4.14x** | 4.38 | **3.11** | 1.41x | 49.8 | **33.3** | **36.4** | 44.4 | BIT-EXACT |
| `rw02_json` | **123.8** | 225.7 | **1.82x** | 2.88 | **2.53** | 1.14x | 49.8 | **33.1** | **36.3** | 43.9 | BIT-EXACT |
| `rw03_crypto` | **94.8** | 250.3 | **2.64x** | 3.63 | **2.88** | 1.26x | 49.8 | **33.0** | **35.8** | 46.1 | BIT-EXACT |
| `rw04_cxx17_ecs` | **58.3** | 96.4 | **1.65x** | 2.55 | **2.34** | 1.09x | 57.5 | **36.2** | **38.4** | 52.3 | BIT-EXACT |
| `rw05_cxx20_query` | **99.6** | 437.7 | **4.40x** | **2.28** | 2.40 | **0.95x** | 111.2 | **54.9** | **69.0** | 115.2 | BIT-EXACT |
| `bench_gemm` | **49.4** | 80.2 | **1.62x** | 30.24 | **20.37** | 1.48x | 49.5 | **32.9** | **36.4** | 44.1 | BIT-EXACT |

**Honest Takeaways**:
- **Where Anvil wins**: **1.42x–4.80x faster compile times** (especially **4.40x–4.80x faster** on C++20 `rw05_cxx20_query`, including in-process Mach-O linking & code-signing with zero `ld`/`codesign` fork), **16%–40% lower compiler peak RSS** than Apple Clang 21.0 across every workload, and faster runtime on `rw01_deflate -O2` (`0.93x`) and `rw05_cxx20_query -O3` (`0.95x`).
- **Big M4 Jump (Kova Wave 13)**: `bench_gemm -O3` jumped **4.10x faster** (`124.0 ms` -> **`30.24 ms`**, now within **`1.48x`** of Apple Clang's NEON auto-vectorized `-O3`!) and shrunk **9.8x smaller** (`484.9 KB` -> **`49.5 KB`**).
- **Where Clang/LLVM still wins**: On tight matrix inner loops (`bench_gemm`), Clang's LLVM NEON auto-vectorizer + loop tiling still runs **~1.48x faster** (`20.37 ms` vs `30.24 ms`), and Clang emits smaller binaries (`33–55 KB` vs Anvil's `50–111 KB`). Closing and reversing the compute-loop gap via TBAA/devirt/Kova Wave 14–16 vectorization & LTO is our M7 target ([`docs/ROADMAP.md`](docs/ROADMAP.md)).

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
| **Semantics & Dialects** | `-fexceptions`/`-fno-exceptions`, `-frtti`/`-fno-rtti`, `-fconcepts`/`-fno-concepts`, `-fcoroutines`/`-fno-coroutines`, `-fmodules`/`-fno-modules`, `-fcontracts`/`-fno-contracts`, `-freflection`/`-fno-reflection`, `-ffreestanding`/`-fhosted`, `-fwrapv`/`-ftrapv`, `-fno-strict-aliasing`, `-fsigned-char`/`-funsigned-char`, `-fshort-enums`, `-fgnu-keywords`/`-fno-gnu-keywords`, `-fms-extensions`/`-fms-compatibility`, `-ftrigraphs`/`-fno-trigraphs` |
| **Pre-Opt Verification** | `--verify-c`, `--fn <name>`, `--contract <expr>`, `--json` |
| **Preprocessor & Deps** | `-E`, `-I`, `-isystem`, `-iquote`, `-idirafter`, `-D`, `-U`, `-include`, `-nostdinc`, `-nostdinc++`, `-M`, `-MM`, `-MD`, `-MMD`, `-MF`, `-MT` |
| **Pipeline, Codegen & Link** | `-S` (`.kir`), `-c` (`.o`/`.obj`), `-o`, `-O0`/`-O1`/`-O2`/`-O3`/`-Os`/`-Oz`, `-g`/`-gdwarf-5`, `-fPIC`/`-fPIE`, `-fvisibility=default\|hidden`, `-fcommon`/`-fno-common`, `-pthread`, `-fsanitize=undefined`, `--verify` (`kova check --mode=strict`), `--emit-kir`, `--target`/`-target`, `-L`, `-l`, `-Wl,...`, `-shared`, `-static` |

### Built-in Freestanding & Core Mini-STL Headers (Architecture A)

Anvil embeds ISO freestanding headers (`preproc/headers.taut`) and **10 Core C++17/C++20 Mini-STL headers** (`preproc/cxx_headers.taut`) directly in the compiler binary:
- **ISO C Freestanding**: `<stddef.h>`, `<stdint.h>`, `<stdbool.h>`, `<stdarg.h>`, `<stdalign.h>`, `<limits.h>`, `<float.h>`, `<iso646.h>`, `<stdckdint.h>`, `<stdatomic.h>`
- **ISO C Hosted Shims**: `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<math.h>`, `<ctype.h>`, `<assert.h>`, `<locale.h>`, `<inttypes.h>`, `<errno.h>`, `<wchar.h>` (plus `<cstdio>`, `<cstdlib>`, `<cstring>`, `<cstddef>`, `<cstdint>`, `<climits>`, `<cfloat>`, `<cstdarg>`, `<cassert>`)
- **Core C++98–C++20 Mini-STL**: `<new>`, `<typeinfo>`, `<utility>`, `<type_traits>`, `<exception>`, `<compare>`, `<concepts>`, `<optional>`, `<string_view>`, `<span>`, `<array>`, `<memory>`, `<vector>`, `<algorithm>`, `<numeric>` (disabled cleanly under `-nostdinc++`).

---

## 3-Tier Direct-Production Formal Verification (`0 sorry`) & Source Token-Hash Pinning

| Tier / Gate | Tool / Target | Verified Properties | Status |
|---|---|---|---|
| **Tier 1 (SMT Static Proofs)** | `taut check --strict-overflow` on `spec/`, `layout/`, `options/` + full workspace check across 5 targets | Zero integer overflow, bounds safety, division safety, alignment & Itanium vtable/vbase/memptr/RTTI invariants across **3,462+ compiler proofs** (`spec`, `layout`, `options`, `abi` checkfree) | **PASS** |
| **Tier 2 (Model Checking)** | `taut modelcheck proofs/protocols.taut` | **5 compiler protocols / 10 exhaustive & fault-injection models**: Preprocessor hide-set anti-recursion, `#pragma pack` stack, Multi-TU tentative/weak/strong linkage, C11 `_Atomic` CAS loop, and C++ RAII exception-unwinding LIFO destructor discipline | **PASS** |
| **Tier 3 (Direct-Production Lean 4)** | `taut run tools/verify_lean4/main.taut --backend kova` | **74/74** certificates exported **DIRECTLY from live production `spec/anvil_spec.taut`** (zero detached mirror copies!) -> `taut verify-proofs --solver lean4` + **54/54** de-bloated universal theorems in [`proofs/lean4/AnvilMetatheory.lean`](proofs/lean4/AnvilMetatheory.lean) (incl. universal `∀ a b` `<=>` antisymmetry/transitivity/lexicographic order, concept constraint subsumption preorder, and universal `∀ a b : Int` Study §05 signed-32 UB & `-fwrapv` soundness) — **128 total Lean 4 proofs, `0 sorry`**, standard axioms only | **PASS** |
| **Production-to-Proof Pinning** | `./build/check_pins && ./build/check_pins --self-test` ([`verify/pins.txt`](verify/pins.txt)) | **39/39** modeled production `.taut` functions pinned via comment/whitespace-insensitive 62-bit dual-prime token hashes; `--self-test` verifies 1-token drift fails closed | **PASS** |

---

## Platform Support

| Target | Data Model | Calling Convention | Object Format | CI Status |
|---|---|---|---|---|
| **macOS ARM64** (`darwin-arm64`) | LP64 | AAPCS64 | Mach-O (`kova exe --dynamic`, zero `cc`/`ld`) | `macos-15` |
| **Linux x86_64** (`linux-x86_64`) | LP64 | System V AMD64 | ELF64 (+ 128 Direct-Production Lean 4 proofs) | `ubuntu-24.04` |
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
taut build tools/run_c_testsuite/main.taut --backend kova --opt O2 -o build/run_c_testsuite && ./build/run_c_testsuite --min-pass 220
taut build tools/run_cfuzz/main.taut --backend kova --opt O2 -o build/run_cfuzz && ./build/run_cfuzz
taut build tools/bench/main.taut --backend kova --opt O2 -o build/bench && ./build/bench
```

---

## Roadmap

See [`docs/ROADMAP.md`](docs/ROADMAP.md) for the complete M0–M7 North Star roadmap (all finalized ISO C89–C23 & C++98–C++26 standards with strict flag gating, `libanvil_rt` + self-compiling upstream Apache-2.0 `libc++`/`libc++abi`/`libunwind`, GCC `c-torture`/`g++.dg` + `sqlite3.c`/`zlib`/`nlohmann/json`/`fmt`, and beating Clang/LLVM in both compile speed & runtime performance).

---

## License

Apache License 2.0 — see [LICENSE](LICENSE).
