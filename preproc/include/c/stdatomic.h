#ifndef _CARVE_STDATOMIC_H
#define _CARVE_STDATOMIC_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
typedef enum memory_order {
  memory_order_relaxed = 0,
  memory_order_consume = 1,
  memory_order_acquire = 2,
  memory_order_release = 3,
  memory_order_acq_rel = 4,
  memory_order_seq_cst = 5
} memory_order;
typedef _Atomic _Bool atomic_bool;
typedef _Atomic char atomic_char;
typedef _Atomic signed char atomic_schar;
typedef _Atomic unsigned char atomic_uchar;
typedef _Atomic short atomic_short;
typedef _Atomic unsigned short atomic_ushort;
typedef _Atomic int atomic_int;
typedef _Atomic unsigned int atomic_uint;
typedef _Atomic long atomic_long;
typedef _Atomic unsigned long atomic_ulong;
typedef _Atomic long long atomic_llong;
typedef _Atomic unsigned long long atomic_ullong;
typedef _Atomic size_t atomic_size_t;
typedef _Atomic ptrdiff_t atomic_ptrdiff_t;
typedef _Atomic intptr_t atomic_intptr_t;
typedef _Atomic uintptr_t atomic_uintptr_t;
typedef _Atomic int8_t atomic_int8_t;
typedef _Atomic uint8_t atomic_uint8_t;
typedef _Atomic int16_t atomic_int16_t;
typedef _Atomic uint16_t atomic_uint16_t;
typedef _Atomic int32_t atomic_int32_t;
typedef _Atomic uint32_t atomic_uint32_t;
typedef _Atomic int64_t atomic_int64_t;
typedef _Atomic uint64_t atomic_uint64_t;
typedef _Atomic int64_t atomic_int_least64_t;
typedef _Atomic uint64_t atomic_uint_least64_t;
typedef struct atomic_flag { _Atomic unsigned char _v; } atomic_flag;
#define ATOMIC_VAR_INIT(v) (v)
#define ATOMIC_FLAG_INIT { 0 }
#define atomic_init(obj, val) (*(obj) = (val))
#define atomic_load(obj) __carve_atomic_load((obj), 5)
#define atomic_load_explicit(obj, ord) __carve_atomic_load((obj), (ord))
#define atomic_store(obj, val) __carve_atomic_store((obj), (val), 5)
#define atomic_store_explicit(obj, val, ord) __carve_atomic_store((obj), (val), (ord))
#define atomic_exchange(obj, val) __carve_atomic_xchg((obj), (val), 5)
#define atomic_exchange_explicit(obj, val, ord) __carve_atomic_xchg((obj), (val), (ord))
#define atomic_fetch_add(obj, val) __carve_atomic_fetch_add((obj), (val), 5)
#define atomic_fetch_add_explicit(obj, val, ord) __carve_atomic_fetch_add((obj), (val), (ord))
#define atomic_fetch_sub(obj, val) __carve_atomic_fetch_sub((obj), (val), 5)
#define atomic_fetch_sub_explicit(obj, val, ord) __carve_atomic_fetch_sub((obj), (val), (ord))
#define atomic_fetch_and(obj, val) __carve_atomic_fetch_and((obj), (val), 5)
#define atomic_fetch_and_explicit(obj, val, ord) __carve_atomic_fetch_and((obj), (val), (ord))
#define atomic_fetch_or(obj, val) __carve_atomic_fetch_or((obj), (val), 5)
#define atomic_fetch_or_explicit(obj, val, ord) __carve_atomic_fetch_or((obj), (val), (ord))
#define atomic_fetch_xor(obj, val) __carve_atomic_fetch_xor((obj), (val), 5)
#define atomic_fetch_xor_explicit(obj, val, ord) __carve_atomic_fetch_xor((obj), (val), (ord))
#define atomic_compare_exchange_strong(obj, exp, des) __carve_atomic_cas((obj), (exp), (des), 5, 5)
#define atomic_compare_exchange_strong_explicit(obj, exp, des, s, f) __carve_atomic_cas((obj), (exp), (des), (s), (f))
#define atomic_compare_exchange_weak(obj, exp, des) __carve_atomic_cas((obj), (exp), (des), 5, 5)
#define atomic_compare_exchange_weak_explicit(obj, exp, des, s, f) __carve_atomic_cas((obj), (exp), (des), (s), (f))
#define atomic_thread_fence(ord) __carve_atomic_fence((ord))
#define atomic_signal_fence(ord) __carve_atomic_fence((ord))
#define atomic_flag_test_and_set(obj) __carve_atomic_xchg(&((obj)->_v), 1, 5)
#define atomic_flag_test_and_set_explicit(obj, ord) __carve_atomic_xchg(&((obj)->_v), 1, (ord))
#define atomic_flag_clear(obj) __carve_atomic_store(&((obj)->_v), 0, 5)
#define atomic_flag_clear_explicit(obj, ord) __carve_atomic_store(&((obj)->_v), 0, (ord))
#endif
