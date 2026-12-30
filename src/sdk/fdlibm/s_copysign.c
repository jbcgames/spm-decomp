#include <fdlibm.h>

double copysign(double x, double y) {
    __HI(x) = (s32)((__HI(x) & 0x7fffffff) | (__HI(y) & (s32)0x80000000));
    return x;
}
