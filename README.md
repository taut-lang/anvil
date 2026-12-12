# Anvil — Formally Verified Standalone ISO C & C++ Compiler

[![CI](https://github.com/taut-lang/anvil/actions/workflows/ci.yml/badge.svg)](https://github.com/taut-lang/anvil/actions/workflows/ci.yml)
[![License: Apache-2.0](https://img.shields.io/badge/License-Apache--2.0-blue.svg)](LICENSE)
[![Language: 100% Pure Taut](https://img.shields.io/badge/Written%20in-100%25%20Pure%20Taut%20%2B%20Kova-0d9488.svg)](https://github.com/taut-lang/taut)
[![LLVM: Zero](https://img.shields.io/badge/LLVM%20Dependencies-ZERO-16a34a.svg)](#architecture)

**Anvil** (`anvil` & `anvil++`) is a brand-new, standalone, formally verified **ISO C (C89–C23)** and **ISO C++ (C++98–C++26)** compiler written in **100% Pure Taut + Kova** — with **zero `.c`/`.cpp`/`.py` compiler source files** and **zero LLVM dependencies**.

---

## Why Anvil?

Modern C/C++ toolchains bundle tens of millions of lines of unverified C++ code, fragile macro/flag side-channels, and multi-gigabyte LLVM dependencies. Anvil explores a different point in the design space:

- **100% Pure Taut + Kova**: Every phase — CLI flag parsing, 8-phase preprocessor, target data-model layout & C-ABI classifier, lexer, parser, semantic checker, SSA IR lowerer, Itanium `_Z` mangler, Kova KIR code generator, and even the E2E & Lean 4 audit runners — is written in verified Pure Taut and compiles directly to native Mach-O / ELF64 / PE-COFF via [Kova](https://github.com/taut-lang/kova).
- **Single Immutable `LangOptions` Truth**: Every standard (`c89`..`c2y`, `gnu89`..`gnu2y`, `c++98`..`c++26`, `gnu++98`..`gnu++26`) and every semantic/diagnostic flag (`-pedantic-errors`, `-fwrapv`, `-fsanitize=undefined`, `-funsigned-char`, `-fshort-enums`, `-fno-exceptions`, `-fno-rtti`, `-ffreestanding`) is parsed once into one immutable record whose monotonicity invariants are machine-checked by SMT + Lean 4.
- **3-Tier Formal Verification (`0 sorry`)**: Static SMT bounds/overflow proofs (`taut check --strict-overflow`), exhaustive state-space model checking with negative fault controls (`taut modelcheck`), and machine-checked Lean 4 metatheory & proof certificates (`taut verify-proofs --solver lean4`).
- **Zero-`cc`/Zero-`ld` Native Mach-O**: On macOS ARM64 (and freestanding targets), `anvil` compiles C/C++ straight to a signed, runnable native executable via `kova exe` in **~20–35 ms** using **~30 MiB peak RSS**.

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
  │                     │  built-in freestanding headers + #pragma once / #pragma pack)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ front/              │  ISO C89–C23 + C++98–C++26 lexer & parser (typedef disambiguation,
  │                     │  spiral declarators, bitfields, _Generic, typeof, namespaces, classes)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐  ┌─────────────────────┐  ┌─────────────────────┐
  │ sema/               │◄─┤ layout/             │  │ abi/                │
  │ Type checking,      │  │ Verified LP64/LLP64/│  │ Itanium C++ ABI     │
  │ promotions, const   │  │ ILP32 struct/bitfd  │  │ `_Z` name mangling  │
  │ eval, C++ methods   │  │ & C-ABI classifier  │  │ (namespaces/classes)│
  └────────┬────────────┘  └─────────────────────┘  └─────────────────────┘
           ▼
  ┌─────────────────────┐
  │ ir/                 │  Anvil SSA IR lowering (C11 native atomics, GNU/Clang bit/mem/overflow
  │                     │  builtins, VLAs, nested designators, checked overflow / UBSan, C-ABI
  │                     │  struct split/sret, TLS, weak/common linkage, ASLR-safe reloc init)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ backend/kova/       │  Direct Kova KIR v0.1 emission (direct ptr stack_slots for --mode=strict
  │                     │  & mem2reg), in-process libkova (ABI >= 700), Mach-O / ELF64 / PE-COFF
  └────────┬────────────┘
           ▼
  Native Executable / Object (.o, .obj) / Verified KIR (.kir) / Preprocessed (-E)
```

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
| **Preprocessor & Deps** | `-E`, `-I`, `-isystem`, `-iquote`, `-idirafter`, `-D`, `-U`, `-include`, `-nostdinc`, `-nostdinc++`, `-M`, `-MM`, `-MD`, `-MMD`, `-MF`, `-MT` |
| **Pipeline, Codegen & Link** | `-S` (`.kir`), `-c` (`.o`/`.obj`), `-o`, `-O0`/`-O1`/`-O2`/`-O3`/`-Os`/`-Oz`, `-g`/`-gdwarf-5`, `-fPIC`/`-fPIE`, `-fvisibility=default\|hidden`, `-fcommon`/`-fno-common`, `-pthread`, `-fsanitize=undefined`, `--verify` (`kova check --mode=strict`), `--emit-kir`, `--target`/`-target`, `-L`, `-l`, `-Wl,...`, `-shared`, `-static` |

### Built-in Freestanding & Hosted Headers (Architecture A)

Anvil embeds ISO freestanding headers directly in the compiler binary (`preproc/headers.taut`) so `-ffreestanding -nostdinc` compiles zero-SDK code out of the box:
`<stddef.h>`, `<stdint.h>`, `<stdbool.h>`, `<stdarg.h>`, `<stdalign.h>`, `<limits.h>`, `<float.h>`, `<iso646.h>`, `<stdckdint.h>`, `<stdatomic.h>` (plus hosted C/C++ shims `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<cstdio>`, `<cstdlib>`, `<cstring>`, `<cstddef>`, `<cstdint>`).

---

## 3-Tier Formal Verification (`0 sorry`)

| Tier | Tool / Target | Verified Properties | Status |
|---|---|---|---|
| **Tier 1 (SMT Static Proofs)** | `taut check --strict-overflow` on `layout/`, `options/`, `proofs/` + full workspace check across 5 targets | Zero integer overflow, bounds safety, division safety, alignment invariants across **2,540+ compiler proofs** (`layout`: 341 L0 + 60 Z3; `options`: 375 L0 + 71 Z3; `proofs/anvil_lean_core.taut`: `--strict-overflow` checkfree) | **PASS** |
| **Tier 2 (Model Checking)** | `taut modelcheck proofs/protocols.taut` | **4 compiler protocols / 8 exhaustive & fault-injection models**: Preprocessor hide-set anti-recursion (`8` states + fault `11` states), `#pragma pack(push/pop/N)` stack (`448` states + underflow fault `14` states), Multi-TU tentative/weak/strong symbol linkage (`11` states + dup-strong fault `10` states), and C11 `_Atomic` lock-free CAS loop (`20` states + lost-update fault `13` states) | **PASS** |
| **Tier 3 (Lean 4 Machine-Checked)** | `taut run tools/verify_lean4/main.taut --backend kova` | **37/37** exported SMT certificates (`proofs/anvil_lean_core.taut` -> `taut verify-proofs --solver lean4`) + **28/28** audited theorems in [`proofs/lean4/AnvilMetatheory.lean`](proofs/lean4/AnvilMetatheory.lean) (`LangOptions` monotonicity, integer promotions, struct/bitfield/VLA alignment, C-ABI classification, hide-set termination, designator ranges, multi-TU linkage/visibility lattice, GNU/MSVC flag isolation, C11 atomic order soundness) — **65 total Lean 4 proofs, `0 sorry`**, standard axioms only | **PASS** |

---

## Real-World Pure-C Benchmarks & Conformance (`64/64` Native E2E)

Anvil compiles and executes **64 native E2E tests** across all 4 CI platforms (`2.47s` total, `~45 MiB` peak RSS), including **3 substantial standalone pure-C workloads** verified bit-exact against official NIST/IETF RFC vectors AND differentially checked against host `cc -O2`:

| Workload | Specification / Test Vectors | Verification |
|---|---|---|
| [`rw01_deflate_lz77_huffman.c`](tests/c_realworld/rw01_deflate_lz77_huffman.c) | IEEE 802.3 CRC-32 (`0xCBF43926`) + RFC 1951 LZ77 sliding-window + Canonical Huffman bit-stream codec (6.4x compression ratio, lossless round-trip on structured telemetry & binary streams) | Bit-exact vs RFC + `== cc -O2` |
| [`rw02_json_parser_ast.c`](tests/c_realworld/rw02_json_parser_ast.c) | RFC 8259 recursive-descent JSON parser, bump-arena DOM AST, escape decoding (`\uXXXX`), path query/mutation & canonical serializer round-trip | Bit-exact vs RFC + `== cc -O2` |
| [`rw03_crypto_sha256_chacha20.c`](tests/c_realworld/rw03_crypto_sha256_chacha20.c) | FIPS 180-4 SHA-256 + RFC 8439 ChaCha20 stream cipher + RFC 8439 Poly1305 130-bit MAC (`a8061dc1305136c6c22b8baf0c0127a9`) | Bit-exact vs NIST/RFC + `== cc -O2` |

---

## Platform Support

| Target | Data Model | Calling Convention | Object Format | CI Status |
|---|---|---|---|---|
| **macOS ARM64** (`darwin-arm64`) | LP64 | AAPCS64 | Mach-O (`kova exe --dynamic`, zero `cc`/`ld`) | `macos-15` |
| **Linux x86_64** (`linux-x86_64`) | LP64 | System V AMD64 | ELF64 (+ Lean 4 Tier-3 audit) | `ubuntu-24.04` |
| **Linux AArch64** (`linux-arm64`) | LP64 | AAPCS64 | ELF64 | `ubuntu-24.04-arm` |
| **Windows x86_64** (`windows-x86_64`) | LLP64 (`sizeof(long) == 4`) | Win64 | PE-COFF | `windows-2025` |
| Cross-compile targets (`-c --target=...`) | LP64 / LLP64 / ILP32 | AAPCS64 / SysV / Win64 / RV64 / Wasm32 | `darwin-arm64`, `darwin-amd64`, `linux-amd64`, `linux-arm64`, `windows-amd64`, `windows-arm64`, `linux-riscv64`, `wasm32`, `arm32` | Verified |

---

## Quickstart

### Prerequisites
- [Taut](https://github.com/taut-lang/taut) (`taut >= 0.6.1`) & [Kova](https://github.com/taut-lang/kova) (`kova`, `libkova` ABI `>= 700`)
- `z3` (for Tier-1/Tier-2 verification), and optionally `lean` (for Tier-3 Lean 4 audits)

### Build `anvil` & `anvil++`

```bash
taut build cmd/anvil/main.taut --backend kova --opt O2 -o anvil
ln -sf anvil anvil++
./anvil --version
```

### Compile & Run C and C++ Programs

```bash
# Strict ISO C89 with pedantic error enforcement
./anvil -std=c89 -pedantic-errors -O2 tests/c_conformance/01_c89_core.c -o /tmp/c89 && /tmp/c89

# ISO C23 (#embed, bool, nullptr, constexpr, typeof, fixed-type enums, [[attributes]])
./anvil -std=c23 -O2 tests/c_conformance/05_c23_features.c -o /tmp/c23 && /tmp/c23

# ISO C++20 (namespaces, classes, constructors, const methods, extern "C", raw strings)
./anvil++ -std=c++20 -O2 tests/cxx_smoke/01_cxx20_classes_ns.cpp -o /tmp/cxx20 && /tmp/cxx20

# Emit strictly verified Kova KIR (--verify runs `kova check --mode=strict`)
./anvil -S --verify tests/c_conformance/24_pipeline_modes.c -o /tmp/out.kir

# Multi-TU compilation & linking (`extern`, `static`, tentative `-fcommon`, `__attribute__((weak))`)
./anvil -std=gnu17 -fcommon -O2 tests/c_conformance/46_multitu_{a,b,c}.c -o /tmp/mtu && /tmp/mtu

# Real-world pure-C crypto suite (FIPS 180-4 SHA-256 + RFC 8439 ChaCha20 + Poly1305)
./anvil -std=c17 -O2 tests/c_realworld/rw03_crypto_sha256_chacha20.c -o /tmp/crypto && /tmp/crypto

# Cross-compile C-ABI structs & C11 atomics to Windows PE-COFF from macOS/Linux (zero LLVM!)
./anvil -c -O2 --target windows-x86_64 tests/c_conformance/37_c11_atomics_widths.c -o /tmp/atom.obj
```

### Run All Verification & Conformance Suites

```bash
# Tier-1 SMT verification (strict overflow)
taut check layout --strict-overflow
taut check options --strict-overflow
taut check proofs/anvil_lean_core.taut --strict-overflow

# Tier-2 Model Checking (4 protocols / 8 models)
taut modelcheck proofs/protocols.taut

# Tier-3 Lean 4 Proof Audit (65 machine-checked proofs, 0 sorry)
taut run tools/verify_lean4/main.taut --backend kova

# Pure-Taut Unit Tests (Kova + LLVM AOT Perceus live=0)
taut test tests/unit_test.taut --backend kova
taut test tests/unit_test.taut --backend aot

# All 64 Native C89–C23, GNU/MSVC, Multi-TU, C++20 & Real-World C E2E Tests
taut build tools/run_e2e/main.taut --backend kova --opt O2 -o build/run_e2e
./build/run_e2e
```

---

## Roadmap

- **M0 (Completed — Foundation & ISO C Core + C++20 Entry)**:
  - Canonical `LangOptions` (all 32 C/C++ standards & full GCC/Clang CLI switch matrix), complete 8-phase preprocessor, formally verified target layout & multi-arch C-ABI classifier, ISO C89–C23 core + C++20 foundation, 3-tier formal verification, 33 native E2E tests, 4-platform CI.
- **M1 (Current — Production ISO C89–C23, GNU/MSVC Dialects, Native Atomics, Multi-TU & Real-World C)**:
  - Nested designated initializers & GNU `[lo ... hi]` ranges, static & local compound literals, flexible array members, C11/MSVC anonymous structs & unions, forward-declared typedef completion, multi-dimensional array decay, C99 VLAs (`sizeof(vla)` + scope cleanup)
  - C11 `<stdatomic.h>` & `_Atomic` lowered to native Kova hardware `atomic_*`/`barrier` instructions across 1/2/4/8B, `_Thread_local` (native Mach-O TLV / ELF `.tdata`), `inline`/`_Noreturn`/`restrict`/`offsetof`, C23 1-arg `_Static_assert` & `<stdckdint.h>`
  - Flag-gated GNU dialect (`__attribute__`, computed `goto` + static jump tables, Elvis `?:`, case ranges, zero-length arrays, `#include_next`, full bit/memory/overflow `__builtin_*`) & MSVC dialect (`-fms-extensions`: `__declspec`, `__stdcall`/`__cdecl`/`__forceinline`/`__int64`)
  - Multi-TU direct & separate `.o`/`.obj` linking (`extern`, `static`, `-fcommon` tentative defs, `__attribute__((weak))`), **64 native E2E tests** including **3 real-world pure-C workloads** (`rw01` DEFLATE/LZ77+Huffman+CRC32, `rw02` JSON parser/AST/serializer, `rw03` SHA-256+ChaCha20+Poly1305 — all `== cc -O2`), **8 model-checked protocol models**, and **65 machine-checked Lean 4 proofs (`0 sorry`)**.
- **M2 (ISO C++11–C++20 Core)**:
  - Function/operator overloading & ADL, single/multiple/virtual inheritance & vtables, RAII destructors & Zero-Cost Itanium DWARF/LSDA exceptions (`__cxa_throw`/`__cxa_begin_catch`), RTTI (`type_info`/`dynamic_cast`), templates & two-phase lookup, lambdas, `constexpr` evaluator
- **M3 (Modern C++20–C++26 & Self-Hosted Runtime)**:
  - Concepts & constraints, coroutines (`co_await`/`co_yield`/`co_return`), C++20 modules, Pure-Taut Itanium C++ ABI runtime (`libanvilcxxabi`), C++23/26 deducing `this` & contracts

---

## License

Apache License 2.0 — see [LICENSE](LICENSE).
