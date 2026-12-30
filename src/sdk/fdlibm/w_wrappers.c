#include <fdlibm.h>

double acos(double x) {
    return __ieee754_acos(x);
}

double atan2(double y, double x) {
    return __ieee754_atan2(y, x);
}

double fmod(double x, double y) {
    return __ieee754_fmod(x, y);
}

double pow(double x, double y) {
    return __ieee754_pow(x, y);
}
