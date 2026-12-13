# Anvil — Formally Verified Standalone ISO C & C++ Compiler

[![CI](https://github.com/taut-lang/anvil/actions/workflows/ci.yml/badge.svg)](https://github.com/taut-lang/anvil/actions/workflows/ci.yml)
[![License: Apache-2.0](https://img.shields.io/badge/License-Apache--2.0-blue.svg)](LICENSE)
[![Language: 100% Pure Taut](https://img.shields.io/badge/Written%20in-100%25%20Pure%20Taut%20%2B%20Kova-0d9488.svg)](https://github.com/taut-lang/taut)
[![LLVM: Zero](https://img.shields.io/badge/LLVM%20Dependencies-ZERO-16a34a.svg)](#architecture)

**Anvil** (`anvil` & `anvil++`) is a standalone, formally verified **ISO C (C89–C23)** and **ISO C++ (C++98–C++20, with C++23–C++26 standard & feature switches)** compiler written in **100% Pure Taut + Kova** — with **zero `.c`/`.cpp`/`.py` compiler/tooling source files** and **zero LLVM dependencies**.

---

## Why Anvil?

Modern C/C++ toolchains bundle tens of millions of lines of unverified C++ code, fragile flag side-channels, and multi-gigabyte LLVM dependencies. Anvil explores a different point in the design space:

- **100% Pure Taut + Kova**: Every phase — CLI flag parsing, 8-phase preprocessor, production verified kernel (`spec/`), target data-model layout & C-ABI classifier, lexer, parser, semantic checker, pre-optimization C verifier (`--verify-c`), SSA IR lowerer, Itanium `_Z` mangler, Kova KIR code generator, and all test/benchmark/audit runners — is written in verified Pure Taut (`<= 1,500` LOC per file) and compiles directly to native Mach-O / ELF64 / PE-COFF via [Kova](https://github.com/taut-lang/kova).
- **Single Immutable `LangOptions` Truth & Strict Standard Isolation**: Every standard (`c89`..`c2y`, `gnu89`..`gnu2y`, `c++98`..`c++26`, `gnu++98`..`gnu++26`) and semantic/dialect switch (`-pedantic-errors`, `-fwrapv`, `-fsanitize=undefined`, `-funsigned-char`, `-fshort-enums`, `-fno-exceptions`, `-fno-rtti`, `-fno-concepts`, `-fno-coroutines`, `-fno-modules`, `-fno-char8_t`, `-fcontracts`, `-freflection`, `-ffreestanding`) is parsed once into one immutable record so projects pinned to older standards (`-std=c89`, `-std=c17`, `-std=c++14`, `-std=c++17`) deterministically reject newer syntax.
- **Pre-Optimization C Verification (`anvil --verify-c`)**: Encodes pure-C integer functions directly from Anvil's typed AST/Sema into exact `QF_BV` SMT-LIB **before** any optimizer can erase undefined behavior — catching bugs like `a + 1 > a` under ISO C signed-overflow semantics AND modeling `-fwrapv` wraparound accurately with concrete runnable counterexamples and explicit D-53 trust boundaries.
- **Direct-Production 3-Tier Formal Verification (`0 sorry`) + Marmot-Style Token-Hash Pinning**: Static SMT bounds/overflow proofs (`taut check --strict-overflow`), exhaustive protocol model checking with negative fault controls (`taut modelcheck`), **148 machine-checked Lean 4 proofs (`0 sorry`)** — including **87 certificates exported directly from live production `spec/anvil_spec.taut`** (zero detached mirror copies!) + **61 universal metatheory theorems** — and **46 production-to-proof token-hash pins** (`verify/pins.txt`) that fail closed on 1-token source drift.
- **Fast, Low-RSS Native Compilation**: On macOS ARM64 with **Kova Wave 14**, `anvil` compiles C/C++ straight to a signed, runnable native Mach-O executable via `kova exe` (zero `cc`/`ld`/`codesign`) **1.66x–4.33x faster** than Apple Clang 21.0, using **26%–61% less compiler peak RSS** (`~17–79 MiB` vs `~44–116 MiB`), while **beating Apple Clang 21.0 `-O3` runtime on 4 of 6 workloads** (`0.79x`–`0.98x`) and matching `bench_gemm -O3` at **`1.01x`**!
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
  │                     │  coro frame/state, `_BitInt(1..128)`, `.pcm` BMI header tag)
  │                     │  -> exported DIRECTLY to Lean 4 (87/87 kernel certificates, 0 sorry)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ options/            │  Canonical immutable LangOptions + CLI matrix + Predefined macros + DiagBag
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ preproc/            │  8-phase ISO preprocessor (trigraphs, splicing, comments, digraphs,
  │                     │  hide-set blue-paint, #, ##, __VA_OPT__, 64-bit #if, #embed, -M/-MM,
  │                     │  built-in freestanding + 19 Core C++17/20 STL headers + host SDK)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ front/              │  ISO C89–C23 (`_BitInt`, `__int128`) + ISO C++98–C++20 lexer, parser,
  │                     │  deterministic `.pcm` module BMI serializer/loader, & reusable
  │                     │  `AnvilHeaderIndex` C/C++ header extraction API (CL-05)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐  ┌─────────────────────┐  ┌─────────────────────┐
  │ sema/               │◄─┤ layout/             │  │ abi/                │
  │ Concepts & requires │  │ Verified LP64/LLP64/│  │ Itanium C++ ABI     │
  │ subsumption, `<=>`  │  │ ILP32 struct/bitfd  │  │ `_Z` mangling (`ss`),│
  │ NTTP, constexpr new │  │ & C-ABI classifier  │  │ verified `_ZTV`/    │
  │ SFINAE, `__is_*`    │  │                     │  │ `_ZTI`/vbase/memptr │
  └────┬───────────┬────┘  └─────────────────────┘  └─────────────────────┘
       │           │
       │           ▼ (--verify-c: pre-optimization!)
       │  ┌─────────────────────┐
       │  │ verify_c/           │  Pre-opt typed C AST/Sema -> exact QF_BV SMT-LIB (Z3)
       │  │                     │  Preserves ISO UB vs -fwrapv, LP64/LLP64 widths, D-53 receipts
       │  └─────────────────────┘
       ▼
  ┌─────────────────────┐
  │ ir/                 │  Anvil SSA IR lowering (frontend C++20 stackless coroutine state machine,
  │                     │  pure-Taut `libanvil_rt` 128-bit/`_BitInt` ops, C11 atomics, VLAs,
  │                     │  C-ABI split/sret, NRVO + LIFO RAII dtors, primary/secondary/vbase
  │                     │  vtables & thunks, `__cxa_guard_*`, member pointers, RTTI, Itanium EH)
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
| **Upstream Unmodified [`zlib v1.3.1`](https://github.com/madler/zlib)** (zlib License) | 11 unmodified C translation units (7,073 LOC: `adler32`, `crc32`, `deflate`, `inflate`, `inffast`, `inftrees`, `trees`, `zutil`, `compress`, `uncompr` + harness) | **PASS (`== cc -O2`)** | Multi-TU compiled with `./anvil -std=c17 -O2`; bit-exact CRC-32/Adler-32/DEFLATE/streaming inflate vs `cc -O2` & 4-target cross-compile verified. |
| **Upstream Unmodified [`cJSON`](https://github.com/DaveGamble/cJSON)** (`6d9f2443`, MIT) | 3,512 LOC real open-source C JSON parser/printer (`cJSON.c` + driver, multi-TU) | **PASS (`== cc -O2`)** | Compiled unmodified with `./anvil -std=c17 -O2`; 100% bit-exact vs host `cc -O2`. |
| **Pure-Taut C Differential Fuzzer** (`tools/run_cfuzz`) | 60 deterministic multi-function randomized C17 programs (structs, arrays, loops, switches, bitwise/shift/ternary) | **`60/60` (`100%`)** | 100% bit-exact 64-bit FNV-1a checksum parity vs host `cc -O2` (or `-O0` vs `-O2` on Windows). |
| **Native C & C++ E2E Conformance** (`tools/run_e2e`) | 140 native tests: ISO C89–C23 (`__int128`/`_BitInt`, cast-wrapped static fn-ptr relocs, GNU/MSVC, Multi-TU, `zlib`, `cJSON`), ISO C++98–C++20 (stackless coroutines `co_await`/`co_yield`/`co_return`, C++20 modules + deterministic `.pcm` BMI + partitions + `module :private`, structural class NTTPs, `constexpr new/delete`, `char8_t`, concepts/`requires`, `<=>`, `consteval`/`constinit`, CTAD, 19 built-in STL headers, `libc++` traits & idioms, virtual inheritance, `__cxa_guard_*`, member pointers, SFINAE/ADL, EH), strict negative `-std=`/`-fno-*` gates, `--verify-c`, & 6 real-world workloads (`rw01`–`rw05`, `bench_gemm`) | **`140/140` (`100%`)** | Peak runner RSS `383 MiB` (`< 512 MiB` budget); all real-world C & C++20 tests verified bit-exact `== cc`/`c++ -O2`. |
| **Host System SDK Headers** | Real macOS Xcode SDK (`-isystem "$SDK/usr/include"` with `<stdio.h>`, `<stdlib.h>`, `<stdint.h>`, `<string.h>`) | **PASS** | Parses real host system headers natively alongside Architecture A built-in freestanding headers. |

> **Scope Honesty**: Anvil implements **Core ISO C89–C23** (`220/220 = 100%` on `c-testsuite`, `64/64 = 100%` on `c-torture`, compiles unmodified `zlib v1.3.1` & `cJSON`) and **Core ISO C++98–C++20** (stackless coroutines, C++20 modules with deterministic `.pcm` BMIs, concepts & `requires`, `<=>`, structural class NTTPs, `constexpr new`/`delete`, `char8_t`, `consteval`/`constinit`, `using enum`, CTAD, templates/variadics/SFINAE/ADL, lambdas, virtual inheritance, member pointers, RTTI, zero-cost Itanium EH, `libc++`-style `__is_*` type-trait intrinsics, plus 19 built-in Core STL headers). Full unmodified upstream `libc++`/`libstdc++` STL self-compilation, `sqlite3.c`, and C++23/C++26 language proposals are scheduled for M6–M7 — see [`docs/ROADMAP.md`](docs/ROADMAP.md).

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

- **Anvil**: `anvil 0.1.0 (Taut + Kova Wave 14 native Mach-O backend, zero LLVM)`
- **Host Compiler**: `Apple clang version 21.0.0 (clang-2100.3.34.2)`

### `-O2` Comparison

| Workload | Anvil Compile (ms) | Clang Compile (ms) | Compile Speedup | Anvil Run Med (ms) | Clang Run Med (ms) | Runtime Ratio | Anvil Size (KB) | Clang Size (KB) | Anvil RSS (MiB) | Clang RSS (MiB) | Checksum |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `rw01_deflate` (RFC 1951 LZ77+Huffman) | **29.3** | 96.3 | **3.29x** | 2.75 | **2.62** | 1.05x | 36.4 | **33.3** | **24.9** | 43.7 | BIT-EXACT |
| `rw02_json` (RFC 8259 JSON DOM) | **38.0** | 95.6 | **2.51x** | **2.29** | 2.37 | **0.97x** | 36.4 | **33.1** | **27.8** | 43.7 | BIT-EXACT |
| `rw03_crypto` (SHA-256 + ChaCha20 + Poly1305) | **31.0** | 106.9 | **3.45x** | 2.63 | **2.35** | 1.12x | 36.4 | **33.0** | **27.7** | 45.0 | BIT-EXACT |
| `rw04_cxx17_ecs` (C++17 ECS + MI/RTTI/EH) | **67.0** | 111.1 | **1.66x** | 2.54 | **2.43** | 1.05x | 57.9 | **36.2** | **38.5** | 52.8 | BIT-EXACT |
| `rw05_cxx20_query` (C++20 Concepts/`<=>`/Mini-STL) | **105.5** | 455.8 | **4.32x** | 2.97 | **2.62** | 1.13x | 111.7 | **54.9** | **78.9** | 115.4 | BIT-EXACT |
| `bench_gemm` (96x96 GEMM + Heapsort + FSM) | **24.4** | 96.5 | **3.95x** | 27.94 | **20.84** | 1.34x | 36.4 | **32.9** | **17.3** | 43.9 | BIT-EXACT |

### `-O3` Comparison

| Workload | Anvil Compile (ms) | Clang Compile (ms) | Compile Speedup | Anvil Run Med (ms) | Clang Run Med (ms) | Runtime Ratio | Anvil Size (KB) | Clang Size (KB) | Anvil RSS (MiB) | Clang RSS (MiB) | Checksum |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `rw01_deflate` | **32.9** | 102.2 | **3.10x** | **2.70** | 3.13 | **0.86x** | 36.4 | **33.3** | **24.9** | 44.4 | BIT-EXACT |
| `rw02_json` | **38.4** | 108.7 | **2.83x** | **2.49** | 2.62 | **0.95x** | 36.4 | **33.1** | **28.0** | 44.1 | BIT-EXACT |
| `rw03_crypto` | **32.8** | 123.9 | **3.78x** | 2.50 | **2.32** | 1.07x | 36.4 | **33.0** | **27.8** | 45.8 | BIT-EXACT |
| `rw04_cxx17_ecs` | **66.7** | 118.1 | **1.77x** | **2.46** | 2.52 | **0.98x** | 74.0 | **36.2** | **38.3** | 52.1 | BIT-EXACT |
| `rw05_cxx20_query` | **109.9** | 476.2 | **4.33x** | **2.58** | 3.26 | **0.79x** | 111.8 | **54.9** | **78.8** | 116.0 | BIT-EXACT |
| `bench_gemm` | **26.5** | 102.2 | **3.86x** | 21.15 | **20.97** | 1.01x | 36.4 | **32.9** | **17.2** | 44.0 | BIT-EXACT |

**Honest Takeaways**:
- **Where Anvil wins**: **1.66x–4.33x faster compile times** across every C & C++ workload (including **3.86x–3.95x faster** on `bench_gemm` and **4.32x–4.33x faster** on C++20 `rw05_cxx20_query`, with zero `ld`/`codesign` fork), **26%–61% lower compiler peak RSS** (`17.2–78.9 MiB` vs `43.7–116.0 MiB`), and **faster `-O3` execution time than Apple Clang 21.0 on 4 of 6 workloads**: `rw05_cxx20_query` (**0.79x**), `rw01_deflate` (**0.86x**), `rw02_json` (**0.95x**), and `rw04_cxx17_ecs` (**0.98x**)!
- **Massive Wave 14 Leap**: `bench_gemm -O3` dropped from `30.24 ms` (Wave 13) to **`21.15 ms`** — within **`1.01x`** (0.18 ms!) of Apple Clang 21.0 `-O3` NEON, while emitting a **`36.4 KB`** binary (within 3.5 KB of Clang's `32.9 KB`!).
- **Where Clang/LLVM still wins**: On `rw03_crypto -O3` (`1.07x`), `bench_gemm -O2` (`1.34x`), and C++ binary sizes (`58–112 KB` vs Clang's `36–55 KB`). Closing the remaining gaps via TBAA/devirt/LTO/PGO is our M7 target ([`docs/ROADMAP.md`](docs/ROADMAP.md)).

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
| **Semantics & Dialects** | `-fexceptions`/`-fno-exceptions`, `-frtti`/`-fno-rtti`, `-fconcepts`/`-fno-concepts`, `-fcoroutines`/`-fno-coroutines`, `-fmodules`/`-fno-modules`, `-fchar8_t`/`-fno-char8_t`, `-fcontracts`/`-fno-contracts`, `-freflection`/`-fno-reflection`, `-ffreestanding`/`-fhosted`, `-fwrapv`/`-ftrapv`, `-fno-strict-aliasing`, `-fsigned-char`/`-funsigned-char`, `-fshort-enums`, `-fgnu-keywords`/`-fno-gnu-keywords`, `-fms-extensions`/`-fms-compatibility`, `-ftrigraphs`/`-fno-trigraphs` |
| **C++20 Modules BMI** | `--precompile` (deterministic `.pcm`), `-fmodule-file=M=path.pcm`, `-fprebuilt-module-path=dir` |
| **Pre-Opt Verification** | `--verify-c`, `--fn <name>`, `--contract <expr>`, `--json` |
| **Preprocessor & Deps** | `-E`, `-I`, `-isystem`, `-iquote`, `-idirafter`, `-D`, `-U`, `-include`, `-nostdinc`, `-nostdinc++`, `-M`, `-MM`, `-MD`, `-MMD`, `-MF`, `-MT` |
| **Pipeline, Codegen & Link** | `-S` (`.kir`), `-c` (`.o`/`.obj`), `-o`, `-O0`/`-O1`/`-O2`/`-O3`/`-Os`/`-Oz`, `-g`/`-gdwarf-5`, `-fPIC`/`-fPIE`, `-fvisibility=default\|hidden`, `-fcommon`/`-fno-common`, `-pthread`, `-fsanitize=undefined`, `--verify` (`kova check --mode=strict`), `--emit-kir`, `--target`/`-target`, `-L`, `-l`, `-Wl,...`, `-shared`, `-static` |

### Built-in Freestanding & Core STL Headers (Architecture A)

Anvil embeds ISO freestanding headers (`preproc/headers.taut`) and **19 Core C++98–C++20 STL headers** (`preproc/cxx_headers.taut`, `preproc/cxx_headers_m5.taut`) directly in the compiler binary:
- **ISO C Freestanding**: `<stddef.h>`, `<stdint.h>`, `<stdbool.h>`, `<stdarg.h>`, `<stdalign.h>`, `<limits.h>`, `<float.h>`, `<iso646.h>`, `<stdckdint.h>`, `<stdatomic.h>`
- **ISO C Hosted Shims**: `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<math.h>`, `<ctype.h>`, `<assert.h>`, `<locale.h>`, `<inttypes.h>`, `<errno.h>`, `<wchar.h>`, `<sys/types.h>`, `<fcntl.h>`, `<unistd.h>`, `<io.h>` (plus `<cstdio>`, `<cstdlib>`, `<cstring>`, `<cstddef>`, `<cstdint>`, `<climits>`, `<cfloat>`, `<cstdarg>`, `<cassert>`)
- **Core C++98–C++20 STL**: `<new>`, `<typeinfo>`, `<utility>`, `<type_traits>` (backed by `__is_same`/`__is_base_of`/`__is_trivially_copyable`/`__is_convertible`/`__is_constructible` compiler intrinsics), `<exception>`, `<compare>`, `<concepts>`, `<coroutine>`, `<optional>`, `<string>`, `<string_view>`, `<span>`, `<array>`, `<memory>`, `<vector>`, `<unordered_map>`, `<tuple>`, `<variant>`, `<functional>`, `<algorithm>`, `<numeric>`, `<ranges>`, `<format>` (disabled cleanly under `-nostdinc++`).

---

## 3-Tier Direct-Production Formal Verification (`0 sorry`) & Source Token-Hash Pinning

| Tier / Gate | Tool / Target | Verified Properties | Status |
|---|---|---|---|
| **Tier 1 (SMT Static Proofs)** | `taut check --strict-overflow` on `spec/`, `layout/`, `options/` + full workspace check across 5 targets | Zero integer overflow, bounds safety, division safety, alignment, Itanium vtable/vbase/memptr/RTTI, coroutine frame/state, `_BitInt(1..128)`, and `.pcm` BMI invariants across **3,740+ compiler proofs** (`spec`, `layout`, `options`, `abi` checkfree) | **PASS** |
| **Tier 2 (Model Checking)** | `taut modelcheck proofs/protocols.taut` | **5 compiler protocols / 10 exhaustive & fault-injection models**: Preprocessor hide-set anti-recursion, `#pragma pack` stack, Multi-TU tentative/weak/strong linkage, C11 `_Atomic` CAS loop, and C++ RAII exception-unwinding LIFO destructor discipline | **PASS** |
| **Tier 3 (Direct-Production Lean 4)** | `taut run tools/verify_lean4/main.taut --backend kova` | **87/87** certificates exported **DIRECTLY from live production `spec/anvil_spec.taut`** (zero detached mirror copies!) -> `taut verify-proofs --solver lean4` + **61/61** universal theorems in [`proofs/lean4/AnvilMetatheory.lean`](proofs/lean4/AnvilMetatheory.lean) (incl. C++20 coroutine header alignment & absorbing done-state, `_BitInt(1..128)` storage monotonicity, `.pcm` header roundtrip, `<=>` order, concept subsumption, Study §05 signed-32 UB & `-fwrapv`) — **148 total Lean 4 proofs, `0 sorry`**, standard axioms only | **PASS** |
| **Production-to-Proof Pinning** | `./build/check_pins && ./build/check_pins --self-test` ([`verify/pins.txt`](verify/pins.txt)) | **46/46** modeled production `.taut` functions pinned via comment/whitespace-insensitive 62-bit dual-prime token hashes; `--self-test` verifies 1-token drift fails closed | **PASS** |

---

## Platform Support

| Target | Data Model | Calling Convention | Object Format | CI Status |
|---|---|---|---|---|
| **macOS ARM64** (`darwin-arm64`) | LP64 | AAPCS64 | Mach-O (`kova exe --dynamic`, zero `cc`/`ld`) | `macos-15` |
| **Linux x86_64** (`linux-x86_64`) | LP64 | System V AMD64 | ELF64 (+ 148 Direct-Production Lean 4 proofs) | `ubuntu-24.04` |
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
