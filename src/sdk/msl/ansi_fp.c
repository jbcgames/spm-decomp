#define SIGDIGLEN 36

typedef struct decimal {
    char sgn;
    char unused;
    short exp;
    struct {
        unsigned char length;
        unsigned char text[SIGDIGLEN];
        unsigned char unused;
    } sig;
} decimal;

typedef struct decform {
    char style;
    char unused;
    short digits;
} decform;

extern double frexp(double x, int* exp);
extern double ldexp(double x, int exp);
extern int __fpclassifyd(double x);
extern int __signbitd(double x);

static inline int __count_trailing_zero_l(unsigned long x) {
    return 32 - __cntlzw(~x & (x - 1));
}

static int __count_trailing_zero_d(double n) {
    unsigned long* array = (unsigned long*)&n;
    unsigned long hi = array[0] | 0x00100000;
    unsigned long lo = array[1];
    int zeros = __count_trailing_zero_l(lo);
    if (lo == 0) {
        return 32 + __count_trailing_zero_l(hi);
    }
    return zeros;
}

static int __must_round(const decimal* d, int pos) {
    unsigned char const* i = d->sig.text + pos;
    if (*i > 5) {
        return 1;
    }
    if (*i < 5) {
        return -1;
    }
    for (++i; i < d->sig.text + d->sig.length; ++i) {
        if (*i != 0) {
            return 1;
        }
    }
    if (d->sig.text[pos - 1] & 1) {
        return 1;
    }
    return -1;
}

static void __dorounddecup(decimal* d, int digits) {
    unsigned char* b = d->sig.text;
    unsigned char* i = b + digits - 1;
    while (1) {
        if (*i < 9) {
            (*i)++;
            break;
        }
        if (i == b) {
            *i = 1;
            d->exp++;
            break;
        }
        *i-- = 0;
    }
}

static void __dorounddecup2(decimal* d, int digits) {
    unsigned char* i;
    unsigned char* b = d->sig.text;
    i = b + digits - 1;
    while (1) {
        if (*i < 9) {
            (*i)++;
            break;
        }
        if (i == b) {
            *i = 1;
            d->exp++;
            break;
        }
        *i-- = 0;
    }
}

static void __rounddec(decimal* d, int digits) {
    if (digits <= 0 || digits >= d->sig.length) {
        return;
    }
    {
        int r = __must_round(d, digits);
        d->sig.length = (unsigned char)digits;
        if (r < 0) {
            return;
        }
    }
    __dorounddecup2(d, digits);
}

void __ull2dec(decimal* result, unsigned long long integer) {
    result->sgn = 0;
    result->sig.length = 0;
    for (; integer != 0; integer /= 10) {
        result->sig.text[result->sig.length++] = (unsigned char)(integer % 10);
    }
    {
        unsigned char* i = result->sig.text;
        unsigned char* j = result->sig.text + result->sig.length;
        for (; i < --j; ++i) {
            unsigned char t = *i;
            *i = *j;
            *j = t;
        }
    }
    result->exp = (short)(result->sig.length - 1);
}

void __timesdec(decimal* result, const decimal* x, const decimal* y) {
    unsigned long accumulator = 0;
    unsigned char mantissa[2 * SIGDIGLEN];
    int i = x->sig.length + y->sig.length - 1;
    unsigned char* ip = mantissa + i + 1;
    unsigned char* ep = ip;

    result->sgn = 0;
    for (; i > 0; --i) {
        int k = y->sig.length - 1;
        int j = i - k - 1;
        int l;
        int t;
        unsigned char const* jp;
        unsigned char const* kp;

        if (j < 0) {
            j = 0;
            k = i - 1;
        }
        jp = x->sig.text + j;
        kp = y->sig.text + k;
        l = k + 1;
        t = x->sig.length - j;
        if (l > t) {
            l = t;
        }
        for (; l > 0; --l, ++jp, --kp) {
            accumulator += (unsigned long)(*jp) * (*kp);
        }
        *--ip = (unsigned char)(accumulator % 10);
        accumulator /= 10;
    }

    result->exp = (short)(x->exp + y->exp);
    if (accumulator) {
        *--ip = (unsigned char)accumulator;
        result->exp++;
    }
    for (i = 0; i < SIGDIGLEN && ip < ep; ++i, ++ip) {
        result->sig.text[i] = *ip;
    }
    result->sig.length = (unsigned char)i;
    if (ip < ep && *ip >= 5) {
        if (*ip == 5) {
            unsigned char* jp = ip + 1;
            for (; jp < ep; ++jp) {
                if (*jp != 0) {
                    goto round;
                }
            }
            if ((*(ip - 1) & 1) == 0) {
                return;
            }
        }
    round:
        __dorounddecup(result, result->sig.length);
    }
}

void __str2dec(decimal* d, const char* s, short exp) {
    int i;
    d->exp = exp;
    d->sgn = 0;
    for (i = 0; i < SIGDIGLEN && *s != 0;) {
        d->sig.text[i++] = (unsigned char)(*s++ - '0');
    }
    d->sig.length = (unsigned char)i;
    if (*s != 0) {
        if (*s < 5) {
            return;
        }
        if (*s > 5) {
            goto round;
        }
        {
            const char* p = s + 1;
            for (; *p != 0; ++p) {
                if (*p != '0') {
                    goto round;
                }
            }
            if ((d->sig.text[i - 1] & 1) == 0) {
                return;
            }
        }
    round:
        __dorounddecup(d, d->sig.length);
    }
}

void __two_exp(decimal* result, long exp) {
    switch (exp) {
    case -64:
        __str2dec(result, "542101086242752217003726400434970855712890625", -20);
        return;
    case -53:
        __str2dec(result, "11102230246251565404236316680908203125", -16);
        return;
    case -32:
        __str2dec(result, "23283064365386962890625", -10);
        return;
    case -16:
        __str2dec(result, "152587890625", -5);
        return;
    case -8:
        __str2dec(result, "390625", -3);
        return;
    case -7:
        __str2dec(result, "78125", -3);
        return;
    case -6:
        __str2dec(result, "15625", -2);
        return;
    case -5:
        __str2dec(result, "3125", -2);
        return;
    case -4:
        __str2dec(result, "625", -2);
        return;
    case -3:
        __str2dec(result, "125", -1);
        return;
    case -2:
        __str2dec(result, "25", -1);
        return;
    case -1:
        __str2dec(result, "5", -1);
        return;
    case 0:
        __str2dec(result, "1", 0);
        return;
    case 1:
        __str2dec(result, "2", 0);
        return;
    case 2:
        __str2dec(result, "4", 0);
        return;
    case 3:
        __str2dec(result, "8", 0);
        return;
    case 4:
        __str2dec(result, "16", 1);
        return;
    case 5:
        __str2dec(result, "32", 1);
        return;
    case 6:
        __str2dec(result, "64", 1);
        return;
    case 7:
        __str2dec(result, "128", 2);
        return;
    case 8:
        __str2dec(result, "256", 2);
        return;
    }
    {
        decimal x2, temp;
        __two_exp(&x2, ((long)((0x80000000UL & exp) >> 31) + exp) >> 1);
        __timesdec(result, &x2, &x2);
        if (exp & 1) {
            temp = *result;
            if (exp > 0) {
                __str2dec(&x2, "2", 0);
            } else {
                __str2dec(&x2, "5", -1);
            }
            __timesdec(result, &temp, &x2);
        }
    }
}

int __equals_dec(const decimal* x, const decimal* y) {
    if (x->sig.text[0] == 0) {
        if (y->sig.text[0] == 0) {
            return 1;
        }
        return 0;
    }
    if (y->sig.text[0] == 0) {
        if (x->sig.text[0] == 0) {
            return 1;
        }
        return 0;
    }
    if (x->exp == y->exp) {
        int i;
        int l = x->sig.length;
        if (l > y->sig.length) {
            l = y->sig.length;
        }
        for (i = 0; i < l; ++i) {
            if (x->sig.text[i] != y->sig.text[i]) {
                return 0;
            }
        }
        if (l == x->sig.length) {
            x = y;
        }
        for (; i < x->sig.length; ++i) {
            if (x->sig.text[i] != 0) {
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

int __less_dec(const decimal* x, const decimal* y) {
    if (x->sig.text[0] == 0) {
        if (y->sig.text[0] != 0) {
            return 1;
        }
        return 0;
    }
    if (y->sig.text[0] == 0) {
        return 0;
    }
    if (x->exp == y->exp) {
        int i;
        int l = x->sig.length;
        if (l > y->sig.length) {
            l = y->sig.length;
        }
        for (i = 0; i < l; ++i) {
            if (x->sig.text[i] < y->sig.text[i]) {
                return 1;
            } else if (y->sig.text[i] < x->sig.text[i]) {
                return 0;
            }
        }
        if (l == x->sig.length) {
            for (; i < y->sig.length; ++i) {
                if (y->sig.text[i] != 0) {
                    return 1;
                }
            }
        }
        return 0;
    }
    return x->exp < y->exp;
}

void __minus_dec(decimal* z, const decimal* x, const decimal* y) {
    int zlen, dexp;
    unsigned char *ib, *i, *ie;
    unsigned char const *jb, *j, *jn;

    *z = *x;
    if (y->sig.text[0] == 0) {
        return;
    }
    zlen = z->sig.length;
    if (zlen < y->sig.length) {
        zlen = y->sig.length;
    }
    dexp = z->exp - y->exp;
    zlen += dexp;
    if (zlen > SIGDIGLEN) {
        zlen = SIGDIGLEN;
    }
    while (z->sig.length < zlen) {
        z->sig.text[z->sig.length++] = 0;
    }
    ib = z->sig.text;
    i = ib + zlen;
    if (y->sig.length + dexp < zlen) {
        i = ib + (y->sig.length + dexp);
    }
    jb = y->sig.text;
    j = jb + (i - ib - dexp);
    jn = j;
    while (i > ib && j > jb) {
        --i;
        --j;
        if (*i < *j) {
            unsigned char* k = i - 1;
            while (*k == 0) {
                --k;
            }
            while (k != i) {
                --*k;
                *++k += 10;
            }
        }
        *i -= *j;
    }
    if (jn - jb < y->sig.length) {
        int round_down = 0;
        if (*jn < 5) {
            round_down = 1;
        } else if (*jn == 5) {
            unsigned char const* je = y->sig.text + y->sig.length;
            for (j = jn + 1; j < je; ++j) {
                if (*j != 0) {
                    goto done;
                }
            }
            i = ib + (jn - jb) + dexp - 1;
            if (*i & 1) {
                round_down = 1;
            }
        }
        if (round_down) {
            if (*i < 1) {
                unsigned char* k = i - 1;
                while (*k == 0) {
                    --k;
                }
                while (k != i) {
                    --*k;
                    *++k += 10;
                }
            }
            *i -= 1;
        }
    }
done:
    for (i = ib; *i == 0; ++i) {}
    if (i > ib) {
        unsigned char dl = (unsigned char)(i - ib);
        z->exp -= dl;
        ie = ib + z->sig.length;
        for (; i < ie; ++i, ++ib) {
            *ib = *i;
        }
        z->sig.length -= dl;
    }
    ib = z->sig.text;
    for (i = ib + z->sig.length; i > ib;) {
        --i;
        if (*i != 0) {
            break;
        }
    }
    z->sig.length = (unsigned char)(i - ib + 1);
}

void __num2dec_internal(decimal* d, double x) {
    char sgn = (char)(__signbitd(x) != 0);
    if (x == 0.0) {
        d->sgn = sgn;
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = 0;
        return;
    }
    if (!(__fpclassifyd(x) > 2)) {
        d->sgn = sgn;
        d->exp = 0;
        d->sig.length = 1;
        d->sig.text[0] = (unsigned char)((__fpclassifyd(x) == 1) ? 'N' : 'I');
        return;
    }
    if (sgn) {
        x = -x;
    }
    {
        int exp;
        double frac = frexp(x, &exp);
        long num_bits_extract = 53 - __count_trailing_zero_d(frac);
        decimal int_d, pow2_d;
        __two_exp(&pow2_d, exp - num_bits_extract);
        __ull2dec(&int_d, (unsigned long long)ldexp(frac, (int)num_bits_extract));
        __timesdec(d, &int_d, &pow2_d);
        d->sgn = sgn;
    }
}

void __num2dec(const decform* f, double x, decimal* d) {
    short digits = f->digits;
    int i;
    __num2dec_internal(d, x);
    if (d->sig.text[0] > 9) {
        return;
    }
    if (digits > SIGDIGLEN) {
        digits = SIGDIGLEN;
    }
    __rounddec(d, digits);
    while (d->sig.length < digits) {
        d->sig.text[d->sig.length++] = 0;
    }
    d->exp -= d->sig.length - 1;
    for (i = 0; i < d->sig.length; ++i) {
        d->sig.text[i] += '0';
    }
}

double __dec2num(const decimal* d) {
    if (d->sig.length <= 0) {
        return 0.0;
    }
    switch (d->sig.text[0]) {
    case '0':
        return 0.0;
    case 'I':
        return (d->sgn ? -1.0 / 0.0 : 1.0 / 0.0);
    case 'N':
        return 0.0 / 0.0;
    }
    {
        static double pow_10[8] = {1e1, 1e2, 1e3, 1e4, 1e5, 1e6, 1e7, 1e8};
        decimal dec = *d;
        unsigned char* i = dec.sig.text;
        unsigned char* e = i + dec.sig.length;
        double first_guess;
        int exponent;

        for (; i < e; ++i) {
            *i -= '0';
        }
        dec.exp += dec.sig.length - 1;
        if (dec.exp < -325) {
            return 0.0;
        }
        if (dec.exp > 310) {
            return 1.0 / 0.0;
        }
        i = dec.sig.text;
        *i = *i;
        {
            unsigned char* ie = i + dec.sig.length;
            unsigned long long temp = 0;
            int n = 0;
            for (; i < ie && n < 19; ++i, ++n) {
                temp = temp * 10 + *i;
            }
            first_guess = (double)temp;
            exponent = dec.exp - n + 1;
        }
        while (exponent > 0) {
            int p = exponent > 8 ? 8 : exponent;
            first_guess *= pow_10[p - 1];
            exponent -= p;
        }
        while (exponent < 0) {
            int p = -exponent > 8 ? 8 : -exponent;
            first_guess /= pow_10[p - 1];
            exponent += p;
        }
        return dec.sgn ? -first_guess : first_guess;
    }
}
