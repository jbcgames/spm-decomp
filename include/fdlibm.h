#ifndef _FDLIBM_H_
#define _FDLIBM_H_

#include <common.h>

#define __HI(x) *(s32 *)&x
#define __LO(x) *(1 + (s32 *)&x)
#define __HIp(x) *(s32 *)x
#define __LOp(x) *(1 + (s32 *)x)

extern double __ieee754_acos(double x);
extern double __ieee754_atan2(double y, double x);
extern double __ieee754_fmod(double x, double y);
extern double __ieee754_pow(double x, double y);
extern int __ieee754_rem_pio2(double x, double *y);
extern double __ieee754_sqrt(double x);

extern double __kernel_cos(double x, double y);
extern int __kernel_rem_pio2(double *x, double *y, int e0, int nx, int prec, const int *ipio2);
extern double __kernel_sin(double x, double y, int iy);
extern double __kernel_tan(double x, double y, int iy);

extern double atan(double x);
extern double copysign(double x, double y);
extern double cos(double x);
extern double floor(double x);
extern double frexp(double x, int *eptr);
extern double ldexp(double value, int exp);
extern double sin(double x);
extern double tan(double x);
extern double acos(double x);
extern double atan2(double y, double x);
extern double fmod(double x, double y);
extern double pow(double x, double y);
extern double sqrt(double x);
extern double scalbn(double x, int n);
extern double nan(const char *tagp);

extern unsigned int __float_nan[];
extern int errno;
extern int __fpclassifyd(double x);
#define EDOM 33
#define ERANGE 34
#define NAN (*(float*)__float_nan)
#endif
