# Anvil — Formally Verified Standalone ISO C & C++ Compiler

[![CI](https://github.com/taut-lang/anvil/actions/workflows/ci.yml/badge.svg)](https://github.com/taut-lang/anvil/actions/workflows/ci.yml)
[![License: Apache-2.0](https://img.shields.io/badge/License-Apache--2.0-blue.svg)](LICENSE)
[![Language: 100% Pure Taut](https://img.shields.io/badge/Written%20in-100%25%20Pure%20Taut%20%2B%20Kova-0d9488.svg)](https://github.com/taut-lang/taut)
[![LLVM: Zero](https://img.shields.io/badge/LLVM%20Dependencies-ZERO-16a34a.svg)](#architecture)

**Anvil** (`anvil` & `anvil++`) is a brand-new, standalone, formally verified **Core ISO C (C89–C23)** and **Core ISO C++ (C++98–C++17, with C++20–C++26 standard switches)** compiler written in **100% Pure Taut + Kova** — with **zero `.c`/`.cpp`/`.py` compiler source files** and **zero LLVM dependencies**.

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
  │ front/              │  ISO C89–C23 + C++98–C++17 lexer & parser (typedef disambiguation,
  │                     │  templates, classes, inheritance, lambdas, range-for, structured
  │                     │  bindings, `if constexpr`, fold expressions, `try`/`catch`/`throw`)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐  ┌─────────────────────┐  ┌─────────────────────┐
  │ sema/               │◄─┤ layout/             │  │ abi/                │
  │ Overload & template │  │ Verified LP64/LLP64/│  │ Itanium C++ ABI     │
  │ instantiation,      │  │ ILP32 struct/bitfd  │  │ `_Z` mangling,      │
  │ inheritance/vtable  │  │ & C-ABI classifier  │  │ verified `_ZTV`/    │
  │ checks, `constexpr` │  │                     │  │ `_ZTI`/`_ZThn` spec │
  └────────┬────────────┘  └─────────────────────┘  └─────────────────────┘
           ▼
  ┌─────────────────────┐
  │ ir/                 │  Anvil SSA IR lowering (C11 atomics, VLAs, C-ABI split/sret,
  │                     │  C++ LIFO RAII dtors, primary/secondary vtables + `_ZThn` thunks,
  │                     │  RTTI `typeid`/`dynamic_cast`, zero-cost Itanium EH `invoke`/
  │                     │  `landingpad`/`resume` with cross-frame RAII unwinding)
  └────────┬────────────┘
           ▼
  ┌─────────────────────┐
  │ backend/kova/       │  Direct Kova Wave 10 KIR v0.1 emission (mem2reg stack_slots,
  │                     │  Itanium LSDA `landingpad` + `resume`, in-process libkova ABI 710,
  │                     │  native Mach-O / ELF64 / PE-COFF — ZERO LLVM)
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
`<stddef.h>`, `<stdint.h>`, `<stdbool.h>`, `<stdarg.h>`, `<stdalign.h>`, `<limits.h>`, `<float.h>`, `<iso646.h>`, `<stdckdint.h>`, `<stdatomic.h>` (plus C++ core freestanding headers `<new>`, `<typeinfo>`, `<utility>`, `<exception>` and hosted C/C++ shims `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<cstdio>`, `<cstdlib>`, `<cstring>`, `<cstddef>`, `<cstdint>`).

---

## 3-Tier Formal Verification (`0 sorry`)

| Tier | Tool / Target | Verified Properties | Status |
|---|---|---|---|
| **Tier 1 (SMT Static Proofs)** | `taut check --strict-overflow` on `layout/`, `options/`, `proofs/` + full workspace check across 5 targets | Zero integer overflow, bounds safety, division safety, alignment & Itanium vtable/RTTI invariants across **3,074+ compiler proofs** (`layout`, `options`, `abi`, `proofs/anvil_lean_core.taut` checkfree) | **PASS** |
| **Tier 2 (Model Checking)** | `taut modelcheck proofs/protocols.taut` | **5 compiler protocols / 10 exhaustive & fault-injection models**: Preprocessor hide-set anti-recursion (`8` / fault `11` states), `#pragma pack(push/pop/N)` stack (`448` / fault `14` states), Multi-TU tentative/weak/strong linkage (`11` / fault `10` states), C11 `_Atomic` lock-free CAS loop (`20` / fault `13` states), and C++ RAII exception-unwinding LIFO destructor discipline (`22` / fault `24` states) | **PASS** |
| **Tier 3 (Lean 4 Machine-Checked)** | `taut run tools/verify_lean4/main.taut --backend kova` | **58/58** exported SMT certificates (`proofs/anvil_lean_core.taut` -> `taut verify-proofs --solver lean4`) + **40/40** audited theorems in [`proofs/lean4/AnvilMetatheory.lean`](proofs/lean4/AnvilMetatheory.lean) (`LangOptions` C89–C23 & C++98–C++26 monotonicity, integer promotions, struct/bitfield/VLA alignment, C-ABI classification, hide-set termination, multi-TU linkage/visibility, GNU/MSVC flag isolation, C11 atomic order soundness, Itanium vtable/MI-thunk/VMI-RTTI invariants, template depth termination, RAII LIFO unwinding) — **98 total Lean 4 proofs, `0 sorry`**, standard axioms only | **PASS** |

---

## Real-World C & C++17 Workloads & Conformance (`94/94` Native E2E)

Anvil compiles and executes **94 native C & C++ E2E tests** across all 4 CI platforms (`~9.3s` total, `~52 MiB` peak RSS), including **4 substantial standalone real-world C & C++17 workloads** verified bit-exact against official NIST/IETF RFC vectors AND differentially checked against host `cc -O2` / `c++ -std=c++17 -O2`:

| Workload | Specification / Features Exercised | Verification |
|---|---|---|
| [`rw01_deflate_lz77_huffman.c`](tests/c_realworld/rw01_deflate_lz77_huffman.c) | IEEE 802.3 CRC-32 (`0xCBF43926`) + RFC 1951 LZ77 sliding-window + Canonical Huffman bit-stream codec (6.4x compression ratio, lossless round-trip) | Bit-exact vs RFC + `== cc -O2` |
| [`rw02_json_parser_ast.c`](tests/c_realworld/rw02_json_parser_ast.c) | RFC 8259 recursive-descent JSON parser, bump-arena DOM AST, escape decoding (`\uXXXX`), path query/mutation & canonical serializer round-trip | Bit-exact vs RFC + `== cc -O2` |
| [`rw03_crypto_sha256_chacha20.c`](tests/c_realworld/rw03_crypto_sha256_chacha20.c) | FIPS 180-4 SHA-256 + RFC 8439 ChaCha20 stream cipher + RFC 8439 Poly1305 130-bit MAC (`a8061dc1305136c6c22b8baf0c0127a9`) | Bit-exact vs NIST/RFC + `== cc -O2` |
| [`rw04_cxx17_ecs_expr_eval.cpp`](tests/cxx_realworld/rw04_cxx17_ecs_expr_eval.cpp) | C++17 RAII template `OwnerArena<Expr, 64>` + ECS `CompStore`, polymorphic AST (`= 0`, `override`, `final`, virtual dtor), multiple inheritance + `dynamic_cast`/`typeid`, capture & generic lambdas, `if constexpr`, fold expressions, structured bindings & native Itanium C++ exception unwinding with cross-frame RAII cleanup | Bit-exact vs `c++ -std=c++17 -O2` |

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

# Real-world C++17 workload (RAII template arena + MI/RTTI + lambdas + Itanium EH unwinding)
./anvil++ -std=c++17 -O2 tests/cxx_realworld/rw04_cxx17_ecs_expr_eval.cpp -o /tmp/rw04 && /tmp/rw04

# Native Itanium C++ exceptions (`try`/`catch`/`throw;` + cross-frame RAII unwinding via Kova Wave 10 LSDA)
./anvil++ -std=c++17 -O2 tests/cxx_conformance/20_cxx_eh_raii_unwind.cpp -o /tmp/eh && /tmp/eh

# Cross-compile C++17 multiple inheritance, RTTI & C11 atomics to Windows PE-COFF (zero LLVM!)
./anvil++ -c -O2 -std=c++17 --target windows-x86_64 tests/cxx_realworld/rw04_cxx17_ecs_expr_eval.cpp -o /tmp/rw04.obj
```

### Run All Verification & Conformance Suites

```bash
# Tier-1 SMT verification (strict overflow)
taut check layout --strict-overflow
taut check options --strict-overflow
taut check proofs/anvil_lean_core.taut --strict-overflow

# Tier-2 Model Checking (5 protocols / 10 models)
taut modelcheck proofs/protocols.taut

# Tier-3 Lean 4 Proof Audit (98 machine-checked proofs, 0 sorry)
taut run tools/verify_lean4/main.taut --backend kova

# Pure-Taut Unit Tests (8 tests, Kova + LLVM AOT Perceus live=0)
taut test tests/unit_test.taut --backend kova
taut test tests/unit_test.taut --backend aot

# All 94 Native C89–C23, GNU/MSVC, Multi-TU, C++98–17 & Real-World C/C++ E2E Tests
taut build tools/run_e2e/main.taut --backend kova --opt O2 -o build/run_e2e
./build/run_e2e
```

---

## Roadmap

- **M0 (Completed — Foundation & ISO C Core + C++20 Entry)**:
  - Canonical `LangOptions` (all 32 C/C++ standards & full GCC/Clang CLI switch matrix), complete 8-phase preprocessor, formally verified target layout & multi-arch C-ABI classifier, ISO C89–C23 core + C++20 foundation, 3-tier formal verification, 33 native E2E tests, 4-platform CI.
- **M1 (Completed — Production ISO C89–C23, GNU/MSVC Dialects, Native Atomics, Multi-TU & Real-World C)**:
  - Nested designated initializers & GNU `[lo ... hi]` ranges, static & local compound literals, flexible array members, C11/MSVC anonymous structs & unions, forward-declared typedef completion, multi-dimensional array decay, C99 VLAs (`sizeof(vla)` + scope cleanup)
  - C11 `<stdatomic.h>` & `_Atomic` lowered to native Kova hardware `atomic_*`/`barrier` instructions across 1/2/4/8B, `_Thread_local` (native Mach-O TLV / ELF `.tdata`), `inline`/`_Noreturn`/`restrict`/`offsetof`, C23 1-arg `_Static_assert` & `<stdckdint.h>`
  - Flag-gated GNU dialect (`__attribute__`, computed `goto` + static jump tables, Elvis `?:`, case ranges, zero-length arrays, `#include_next`, full bit/memory/overflow `__builtin_*`) & MSVC dialect (`-fms-extensions`: `__declspec`, `__stdcall`/`__cdecl`/`__forceinline`/`__int64`), Multi-TU direct & separate `.o`/`.obj` linking, 3 real-world pure-C workloads (`rw01`–`rw03`, all `== cc -O2`).
- **M2 (Current — Core ISO C++98–C++17, Itanium C++ ABI, Templates, RAII, RTTI & Native Exceptions)**:
  - Core C++98–C++17 language: classes, access specifiers, member initializer lists, delegating constructors, `= default`/`= delete`, deterministic LIFO RAII destructors (normal exit, `return`, `break`/`continue`, AND exception unwinding), single & multiple inheritance, `virtual`/`override`/`final`, pure virtual (`= 0`) abstract classes, virtual destructors, `new`/`delete`/`new[]`/`delete[]`/placement `new`
  - Lvalue (`T&`) & rvalue (`T&&`) references, `std::move`, copy/move constructors & assignment, function & operator overloading (35 operators), nested/inline namespaces, `using namespace`/`using` aliases, `enum class`
  - Function, class, member, alias & variadic templates (`typename...`, `sizeof...`, pack expansion, C++17 fold expressions), `constexpr` functions, `if constexpr`, `decltype`, `noexcept`, lambdas (`[]`/`[=]`/`[&]`/captures/fn-ptr decay/C++14 generic `[](auto x)`), range-for & C++17 structured bindings (freestanding core headers; full STL/libstdc++ headers planned in M3+)
  - Itanium C++ ABI (`_Z` mangling, primary & secondary `_ZTV` vtables + `_ZThn` non-virtual thunks, `_ZTI`/`_ZTS` RTTI with `typeid`/`dynamic_cast`, AND **native zero-cost C++ exceptions via Kova Wave 10 LSDA** `personality @__gxx_personality_v0`, `invoke`, `landingpad`, `resume` interoperating with `libc++abi`/`libstdc++`)
  - Strict `-std=c++98/11/14/17/20`, `-fno-exceptions` & `-fno-rtti` enforcement, **94 native C & C++ E2E tests** including **4 real-world workloads** (`rw01`–`rw04`, all bit-exact vs `cc`/`c++ -O2`), **10 model-checked protocol models**, and **98 machine-checked Lean 4 proofs (`0 sorry`)**.
- **M3 (Next — External C/C++ Compliance Suites, `--verify-c` Formal C Verification & Modern C++20–C++26)**:
  - External C compliance suite (`c-testsuite` & real-world open-source C projects), `--verify-c` SMT verification mode for C programs, C++20 concepts & constraints (`requires`), coroutines (`co_await`/`co_yield`/`co_return`), modules, Pure-Taut Itanium C++ ABI runtime (`libanvilcxxabi`), and C++23/26 deducing `this` & contracts

---

## License

Apache License 2.0 — see [LICENSE](LICENSE).
