#ifndef _CARVE_STDINT_H
#define _CARVE_STDINT_H
typedef signed char int8_t;
typedef unsigned char uint8_t;
typedef short int16_t;
typedef unsigned short uint16_t;
typedef int int32_t;
typedef unsigned int uint32_t;
typedef {{I64_TY}} int64_t;
typedef {{U64_TY}} uint64_t;
typedef int8_t int_least8_t;
typedef uint8_t uint_least8_t;
typedef int16_t int_least16_t;
typedef uint16_t uint_least16_t;
typedef int32_t int_least32_t;
typedef uint32_t uint_least32_t;
typedef int64_t int_least64_t;
typedef uint64_t uint_least64_t;
typedef int8_t int_fast8_t;
typedef uint8_t uint_fast8_t;
typedef int32_t int_fast16_t;
typedef uint32_t uint_fast16_t;
typedef int32_t int_fast32_t;
typedef uint32_t uint_fast32_t;
typedef int64_t int_fast64_t;
typedef uint64_t uint_fast64_t;
typedef {{IPTR_TY}} intptr_t;
typedef {{UPTR_TY}} uintptr_t;
typedef {{I64_TY}} intmax_t;
typedef {{U64_TY}} uintmax_t;
#define INT8_MIN (-128)
#define INT8_MAX 127
#define UINT8_MAX 255
#define INT16_MIN (-32768)
#define INT16_MAX 32767
#define UINT16_MAX 65535
#define INT32_MIN (-2147483647 - 1)
#define INT32_MAX 2147483647
#define UINT32_MAX 4294967295U
#define INT64_MIN (-9223372036854775807{{C64_SUF}} - 1)
#define INT64_MAX 9223372036854775807{{C64_SUF}}
#define UINT64_MAX 18446744073709551615{{U64_SUF}}
#define SIZE_MAX {{SIZE_MAX}}
#define INT8_C(x) (x)
#define UINT8_C(x) (x)
#define INT16_C(x) (x)
#define UINT16_C(x) (x)
#define INT32_C(x) (x)
#define UINT32_C(x) (x ## U)
#define INT64_C(x) (x ## {{C64_SUF}})
#define UINT64_C(x) (x ## {{U64_SUF}})
#endif
