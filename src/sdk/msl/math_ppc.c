extern double frexp(double x, int* exp);
extern double ldexp(double x, int exp);

double scalbn(double x, int n) {
    int exp;
    double res = frexp(x, &exp);
    exp += n;
    return ldexp(res, exp);
}
