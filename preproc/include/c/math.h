#ifndef _CARVE_MATH_H
#define _CARVE_MATH_H
{{EXT_OPEN}}double fabs(double x);
double sqrt(double x);
double floor(double x);
double ceil(double x);
double round(double x);
double trunc(double x);
double fmod(double x, double y);
double fma(double x, double y, double z);
double hypot(double x, double y);
double cbrt(double x);
double sin(double x);
double cos(double x);
double tan(double x);
double asin(double x);
double acos(double x);
double atan(double x);
double atan2(double y, double x);
double sinh(double x);
double cosh(double x);
double tanh(double x);
double exp(double x);
double exp2(double x);
double log(double x);
double log2(double x);
double log10(double x);
double pow(double x, double y);
double copysign(double x, double y);
double ldexp(double x, int exp);
double frexp(double x, int *exp);
double modf(double x, double *iptr);
#define isnan(x) ((x) != (x))
#define isinf(x) (((x) == (x)) && (((x) - (x)) != 0.0))
{{EXT_CLOSE}}#endif
