#ifndef _CARVE_COMPLEX_H
#define _CARVE_COMPLEX_H
#define complex _Complex
#define _Complex_I 1.0fi
#define I _Complex_I
#define CMPLX(x, y) __builtin_complex((double)(x), (double)(y))
#define CMPLXF(x, y) __builtin_complex((float)(x), (float)(y))
#define CMPLXL(x, y) __builtin_complex((long double)(x), (long double)(y))
static inline double creal(_Complex double z) { return __real__ z; }
static inline double cimag(_Complex double z) { return __imag__ z; }
static inline float crealf(_Complex float z) { return __real__ z; }
static inline float cimagf(_Complex float z) { return __imag__ z; }
static inline long double creall(_Complex long double z) { return __real__ z; }
static inline long double cimagl(_Complex long double z) { return __imag__ z; }
static inline _Complex double conj(_Complex double z) { return ~z; }
static inline _Complex float conjf(_Complex float z) { return ~z; }
static inline _Complex long double conjl(_Complex long double z) { return ~z; }
{{EXT_OPEN}}double cabs(_Complex double z);
float cabsf(_Complex float z);
double carg(_Complex double z);
float cargf(_Complex float z);
_Complex double cproj(_Complex double z);
_Complex float cprojf(_Complex float z);
_Complex double cexp(_Complex double z);
_Complex float cexpf(_Complex float z);
_Complex double clog(_Complex double z);
_Complex float clogf(_Complex float z);
_Complex double csqrt(_Complex double z);
_Complex float csqrtf(_Complex float z);
_Complex double cpow(_Complex double x, _Complex double y);
_Complex float cpowf(_Complex float x, _Complex float y);
_Complex double csin(_Complex double z);
_Complex float csinf(_Complex float z);
_Complex double ccos(_Complex double z);
_Complex float ccosf(_Complex float z);
_Complex double ctan(_Complex double z);
_Complex float ctanf(_Complex float z);
_Complex double csinh(_Complex double z);
_Complex float csinhf(_Complex float z);
_Complex double ccosh(_Complex double z);
_Complex float ccoshf(_Complex float z);
_Complex double ctanh(_Complex double z);
_Complex float ctanhf(_Complex float z);
_Complex double casin(_Complex double z);
_Complex float casinf(_Complex float z);
_Complex double cacos(_Complex double z);
_Complex float cacosf(_Complex float z);
_Complex double catan(_Complex double z);
_Complex float catanf(_Complex float z);
_Complex double casinh(_Complex double z);
_Complex float casinhf(_Complex float z);
_Complex double cacosh(_Complex double z);
_Complex float cacoshf(_Complex float z);
_Complex double catanh(_Complex double z);
_Complex float catanhf(_Complex float z);
{{EXT_CLOSE}}static inline long double cabsl(_Complex long double z) { return cabs(z); }
static inline long double cargl(_Complex long double z) { return carg(z); }
static inline _Complex long double cprojl(_Complex long double z) { return cproj(z); }
static inline _Complex long double cexpl(_Complex long double z) { return cexp(z); }
static inline _Complex long double clogl(_Complex long double z) { return clog(z); }
static inline _Complex long double csqrtl(_Complex long double z) { return csqrt(z); }
static inline _Complex long double cpowl(_Complex long double x, _Complex long double y) { return cpow(x, y); }
static inline _Complex long double csinl(_Complex long double z) { return csin(z); }
static inline _Complex long double ccosl(_Complex long double z) { return ccos(z); }
static inline _Complex long double ctanl(_Complex long double z) { return ctan(z); }
static inline _Complex long double csinhl(_Complex long double z) { return csinh(z); }
static inline _Complex long double ccoshl(_Complex long double z) { return ccosh(z); }
static inline _Complex long double ctanhl(_Complex long double z) { return ctanh(z); }
static inline _Complex long double casinl(_Complex long double z) { return casin(z); }
static inline _Complex long double cacosl(_Complex long double z) { return cacos(z); }
static inline _Complex long double catanl(_Complex long double z) { return catan(z); }
static inline _Complex long double casinhl(_Complex long double z) { return casinh(z); }
static inline _Complex long double cacoshl(_Complex long double z) { return cacosh(z); }
static inline _Complex long double catanhl(_Complex long double z) { return catanh(z); }
#endif
