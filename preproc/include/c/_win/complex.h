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
#include <math.h>
static inline double cabs(_Complex double z) { return hypot(__real__ z, __imag__ z); }
static inline float cabsf(_Complex float z) { return (float)hypot((double)__real__ z, (double)__imag__ z); }
static inline long double cabsl(_Complex long double z) { return cabs(z); }
static inline double carg(_Complex double z) { return atan2(__imag__ z, __real__ z); }
static inline float cargf(_Complex float z) { return (float)atan2((double)__imag__ z, (double)__real__ z); }
static inline long double cargl(_Complex long double z) { return carg(z); }
static inline _Complex double cproj(_Complex double z) { double r = __real__ z, i = __imag__ z; if (isinf(r) || isinf(i)) return CMPLX(1.0 / 0.0, copysign(0.0, i)); return z; }
static inline _Complex float cprojf(_Complex float z) { _Complex double w = cproj((_Complex double)z); return CMPLXF((float)__real__ w, (float)__imag__ w); }
static inline _Complex long double cprojl(_Complex long double z) { return cproj(z); }
static inline _Complex double cexp(_Complex double z) { double e = exp(__real__ z); return CMPLX(e * cos(__imag__ z), e * sin(__imag__ z)); }
static inline _Complex float cexpf(_Complex float z) { _Complex double w = cexp((_Complex double)z); return CMPLXF((float)__real__ w, (float)__imag__ w); }
static inline _Complex long double cexpl(_Complex long double z) { return cexp(z); }
static inline _Complex double clog(_Complex double z) { return CMPLX(log(cabs(z)), carg(z)); }
static inline _Complex float clogf(_Complex float z) { _Complex double w = clog((_Complex double)z); return CMPLXF((float)__real__ w, (float)__imag__ w); }
static inline _Complex long double clogl(_Complex long double z) { return clog(z); }
static inline _Complex double csqrt(_Complex double z) { double r = cabs(z), a = __real__ z, b = __imag__ z; double u = sqrt(0.5 * (r + fabs(a))); if (u == 0.0) return CMPLX(0.0, 0.0); double v = b / (2.0 * u); return a >= 0.0 ? CMPLX(u, v) : CMPLX(fabs(v), copysign(u, b)); }
static inline _Complex float csqrtf(_Complex float z) { _Complex double w = csqrt((_Complex double)z); return CMPLXF((float)__real__ w, (float)__imag__ w); }
static inline _Complex long double csqrtl(_Complex long double z) { return csqrt(z); }
static inline _Complex double cpow(_Complex double x, _Complex double y) { return cexp(y * clog(x)); }
static inline _Complex float cpowf(_Complex float x, _Complex float y) { _Complex double w = cpow((_Complex double)x, (_Complex double)y); return CMPLXF((float)__real__ w, (float)__imag__ w); }
static inline _Complex long double cpowl(_Complex long double x, _Complex long double y) { return cpow(x, y); }
static inline _Complex double csin(_Complex double z) { double x = __real__ z, y = __imag__ z; return CMPLX(sin(x) * cosh(y), cos(x) * sinh(y)); }
static inline _Complex float csinf(_Complex float z) { _Complex double w = csin((_Complex double)z); return CMPLXF((float)__real__ w, (float)__imag__ w); }
static inline _Complex long double csinl(_Complex long double z) { return csin(z); }
static inline _Complex double ccos(_Complex double z) { double x = __real__ z, y = __imag__ z; return CMPLX(cos(x) * cosh(y), -sin(x) * sinh(y)); }
static inline _Complex float ccosf(_Complex float z) { _Complex double w = ccos((_Complex double)z); return CMPLXF((float)__real__ w, (float)__imag__ w); }
static inline _Complex long double ccosl(_Complex long double z) { return ccos(z); }
static inline _Complex double ctan(_Complex double z) { return csin(z) / ccos(z); }
static inline _Complex float ctanf(_Complex float z) { _Complex double w = ctan((_Complex double)z); return CMPLXF((float)__real__ w, (float)__imag__ w); }
static inline _Complex long double ctanl(_Complex long double z) { return ctan(z); }
static inline _Complex double csinh(_Complex double z) { double x = __real__ z, y = __imag__ z; return CMPLX(sinh(x) * cos(y), cosh(x) * sin(y)); }
static inline _Complex float csinhf(_Complex float z) { _Complex double w = csinh((_Complex double)z); return CMPLXF((float)__real__ w, (float)__imag__ w); }
static inline _Complex long double csinhl(_Complex long double z) { return csinh(z); }
static inline _Complex double ccosh(_Complex double z) { double x = __real__ z, y = __imag__ z; return CMPLX(cosh(x) * cos(y), sinh(x) * sin(y)); }
static inline _Complex float ccoshf(_Complex float z) { _Complex double w = ccosh((_Complex double)z); return CMPLXF((float)__real__ w, (float)__imag__ w); }
static inline _Complex long double ccoshl(_Complex long double z) { return ccosh(z); }
static inline _Complex double ctanh(_Complex double z) { return csinh(z) / ccosh(z); }
static inline _Complex float ctanhf(_Complex float z) { _Complex double w = ctanh((_Complex double)z); return CMPLXF((float)__real__ w, (float)__imag__ w); }
static inline _Complex long double ctanhl(_Complex long double z) { return ctanh(z); }
#endif
