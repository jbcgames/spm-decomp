#include "msl_internal.h"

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

extern double __dec2num(const decimal* d);
extern double nan(const char* arg);
extern double ldexp(double x, int exp);
extern int __float_huge[];
extern int __double_huge[];
extern int __float_nan[];

struct __locale_ctype {
    char* name;
    void* ctype_ext;
    unsigned short* ctype_map_ptr;
    unsigned char* upper_map_ptr;
    unsigned char* lower_map_ptr;
    unsigned char* lower_map_ptr2;
};

struct __locale {
    struct __locale* next_locale;
    char locale_name[48];
    void* collate_cmpt_ptr;
    struct __locale_ctype* ctype_cmpt_ptr;
};

extern struct __locale _current_locale;

struct lconv {
    char* decimal_point;
    char* thousands_sep;
    char* grouping;
    char* mon_decimal_point;
    char* mon_thousands_sep;
    char* mon_grouping;
    char* positive_sign;
    char* negative_sign;
    char* currency_symbol;
    char frac_digits;
    char p_cs_precedes;
    char n_cs_precedes;
    char p_sep_by_space;
    char n_sep_by_space;
    char p_sign_posn;
    char n_sign_posn;
    char* int_curr_symbol;
    char int_frac_digits;
    char int_p_cs_precedes;
    char int_n_cs_precedes;
    char int_p_sep_by_space;
    char int_n_sep_by_space;
    char int_p_sign_posn;
    char int_n_sign_posn;
};
extern struct lconv __lconv;

static inline int isspace(int c) {
    return (c < 0 || c >= 0x100) ? 0 : (int)(_current_locale.ctype_cmpt_ptr->ctype_map_ptr[c] & 0x0100);
}
static inline int isdigit(int c) {
    return (c < 0 || c >= 0x100) ? 0 : (int)(_current_locale.ctype_cmpt_ptr->ctype_map_ptr[c] & 0x0008);
}
static inline int isxdigit(int c) {
    return (c < 0 || c >= 0x100) ? 0 : (int)(_current_locale.ctype_cmpt_ptr->ctype_map_ptr[c] & 0x0200);
}
static inline int isalpha(int c) {
    return (c < 0 || c >= 0x100) ? 0 : (int)(_current_locale.ctype_cmpt_ptr->ctype_map_ptr[c] & 0x0001);
}
static inline int toupper(int c) {
    return (c < 0 || c >= 0x100) ? c : (int)_current_locale.ctype_cmpt_ptr->upper_map_ptr[c];
}

enum scan_states {
    start = 0x0001,
    sig_start = 0x0002,
    leading_sig_zeroes = 0x0004,
    int_digit_loop = 0x0008,
    frac_start = 0x0010,
    frac_digit_loop = 0x0020,
    sig_end = 0x0040,
    exp_start = 0x0080,
    leading_exp_digit = 0x0100,
    leading_exp_zeroes = 0x0200,
    exp_digit_loop = 0x0400,
    finished = 0x0800,
    failure = 0x1000,
    nan_state = 0x2000,
    infin_state = 0x4000,
    hex_state = 0x8000
};

enum hex_scan_states {
    not_hex = 0x0000,
    hex_start = 0x0001,
    hex_leading_sig_zeroes = 0x0002,
    hex_int_digit_loop = 0x0004,
    hex_frac_digit_loop = 0x0008,
    hex_sig_end = 0x0010,
    hex_exp_start = 0x0020,
    hex_leading_exp_digit = 0x0040,
    hex_leading_exp_zeroes = 0x0080,
    hex_exp_digit_loop = 0x0100
};

#define MAX_SIG_DIG 20
#define final_state(scan_state) (scan_state & (finished | failure))
#define hex_final_state(scan_state) (scan_state & (finished | failure))

#define fetch() (count++, (*ReadProc)(ReadProcArg, 0, 0))
#define unfetch(c) (count--, (*ReadProc)(ReadProcArg, c, 1))

#define DBL_MAX 1.7976931348623157e+308
#define DBL_MIN 2.2250738585072014e-308
#define HUGE_VAL (*(double*)__double_huge)

long double __strtold(int max_width, int (*ReadProc)(void*, int, int), void* ReadProcArg, int* chars_scanned, int* overflow) {
    int scan_state = start;
    int hex_scan_state = not_hex;
    int count = 0;
    int spaces = 0;
    int c;
    decimal d = {0, 0, 0, {0, ""}};
    int sig_negative = 0;
    int exp_negative = 0;
    long exp_value = 0;
    int exp_adjust = 0;
    long double result;
    int sign_detected = 0;
    int radix_marker = *(unsigned char*)__lconv.decimal_point;
    unsigned char* chptr;
    unsigned char mantissa[8];
    unsigned long long* uptr = (unsigned long long*)mantissa;
    unsigned long long mantissa_digits;
    unsigned long exponent = 0;
    int ui;
    unsigned char uch, uch1;
    int NibbleIndex;
    int expsign = 0;
    int exp_digits = 0;
    unsigned int intdigits = 0;

    *overflow = 0;
    c = fetch();

    while (count <= max_width && c != EOF && !final_state(scan_state)) {
        switch (scan_state) {
        case start:
            if (isspace(c)) {
                c = fetch();
                count--;
                spaces++;
                break;
            }
            switch (toupper(c)) {
            case '-':
                sig_negative = 1;
            case '+':
                c = fetch();
                sign_detected = 1;
                break;
            case 'I':
                c = fetch();
                scan_state = infin_state;
                break;
            case 'N':
                c = fetch();
                scan_state = nan_state;
                break;
            default:
                scan_state = sig_start;
                break;
            }
            break;

        case infin_state: {
            int i = 1;
            char model[] = "INFINITY";
            while ((i < 8) && (toupper(c) == model[i])) {
                i++;
                c = fetch();
            }
            if ((i == 3) || (i == 8)) {
                if (sig_negative) {
                    result = -(*(float*)__float_huge);
                } else {
                    result = (*(float*)__float_huge);
                }
                *chars_scanned = spaces + i + sign_detected;
                return result;
            } else {
                scan_state = failure;
            }
            break;
        }

        case nan_state: {
            int i = 1, j = 0;
            char model[] = "NAN(";
            char nan_arg[32] = "";
            while ((i < 4) && (toupper(c) == model[i])) {
                i++;
                c = fetch();
            }
            if ((i == 3) || (i == 4)) {
                if (i == 4) {
                    while ((j < 32) && (isdigit(c) || isalpha(c) || (c == '_'))) {
                        nan_arg[j++] = c;
                        c = fetch();
                    }
                    if (c != ')') {
                        scan_state = failure;
                        break;
                    } else {
                        j++;
                    }
                }
                nan_arg[j] = '\0';
                if (sig_negative) {
                    result = -nan(nan_arg);
                } else {
                    result = nan(nan_arg);
                }
                *chars_scanned = spaces + i + j + sign_detected;
                return result;
            } else {
                scan_state = failure;
            }
            break;
        }

        case sig_start:
            if (c == radix_marker) {
                scan_state = frac_start;
                c = fetch();
                break;
            }
            if (!isdigit(c)) {
                scan_state = failure;
                break;
            }
            if (c == '0') {
                c = fetch();
                if (toupper(c) == 'X') {
                    scan_state = hex_state;
                    hex_scan_state = hex_start;
                } else {
                    scan_state = leading_sig_zeroes;
                }
                break;
            }
            scan_state = int_digit_loop;
            break;

        case leading_sig_zeroes:
            if (c == '0') {
                c = fetch();
                break;
            }
            scan_state = int_digit_loop;
            break;

        case int_digit_loop:
            if (!isdigit(c)) {
                if (c == radix_marker) {
                    scan_state = frac_digit_loop;
                    c = fetch();
                } else {
                    scan_state = sig_end;
                }
                break;
            }
            if (d.sig.length < MAX_SIG_DIG) {
                d.sig.text[d.sig.length++] = c;
            } else {
                exp_adjust++;
            }
            c = fetch();
            break;

        case frac_start:
            if (!isdigit(c)) {
                scan_state = failure;
                break;
            }
            scan_state = frac_digit_loop;
            break;

        case frac_digit_loop:
            if (!isdigit(c)) {
                scan_state = sig_end;
                break;
            }
            if (d.sig.length < MAX_SIG_DIG) {
                if (c != '0' || d.sig.length) {
                    d.sig.text[d.sig.length++] = c;
                }
                exp_adjust--;
            }
            c = fetch();
            break;

        case sig_end:
            if (toupper(c) == 'E') {
                scan_state = exp_start;
                c = fetch();
                break;
            }
            scan_state = finished;
            break;

        case exp_start:
            if (c == '+') {
                c = fetch();
            } else if (c == '-') {
                c = fetch();
                exp_negative = 1;
            }
            scan_state = leading_exp_digit;
            break;

        case leading_exp_digit:
            if (!isdigit(c)) {
                scan_state = failure;
                break;
            }
            if (c == '0') {
                scan_state = leading_exp_zeroes;
                c = fetch();
                break;
            }
            scan_state = exp_digit_loop;
            break;

        case leading_exp_zeroes:
            if (c == '0') {
                c = fetch();
                break;
            }
            scan_state = exp_digit_loop;
            break;

        case exp_digit_loop:
            if (!isdigit(c)) {
                scan_state = finished;
                break;
            }
            exp_value = exp_value * 10 + (c - '0');
            if (exp_value > 32767) {
                *overflow = 1;
            }
            c = fetch();
            break;

        case hex_state: {
            switch (hex_scan_state) {
            case hex_start:
                memset(mantissa, 0, sizeof(mantissa));
                chptr = mantissa;
                mantissa_digits = 28;
                intdigits = 0;
                NibbleIndex = 0;
                hex_scan_state = hex_leading_sig_zeroes;
                c = fetch();
                break;

            case hex_leading_sig_zeroes:
                if (c == '0') {
                    c = fetch();
                    break;
                }
                hex_scan_state = hex_int_digit_loop;
                break;

            case hex_int_digit_loop:
                if (!isxdigit(c)) {
                    if (c == radix_marker) {
                        hex_scan_state = hex_frac_digit_loop;
                        c = fetch();
                    } else {
                        hex_scan_state = hex_sig_end;
                    }
                    break;
                }
                if (intdigits < mantissa_digits) {
                    intdigits++;
                    uch = *(chptr + NibbleIndex / 2);
                    ui = toupper(c);
                    if (ui >= 'A') {
                        ui = ui - 'A' + 10;
                    } else {
                        ui -= '0';
                    }
                    uch1 = (unsigned char)ui;
                    if ((NibbleIndex % 2) != 0) {
                        uch |= uch1;
                    } else {
                        uch |= (unsigned char)(uch1 << 4);
                    }
                    *(chptr + NibbleIndex++ / 2) = uch;
                    c = fetch();
                } else {
                    c = fetch();
                }
                break;

            case hex_frac_digit_loop:
                if (!isxdigit(c)) {
                    hex_scan_state = hex_sig_end;
                    break;
                }
                if (intdigits < mantissa_digits) {
                    uch = *(chptr + NibbleIndex / 2);
                    ui = toupper(c);
                    if (ui >= 'A') {
                        ui = ui - 'A' + 10;
                    } else {
                        ui -= '0';
                    }
                    uch1 = (unsigned char)ui;
                    if ((NibbleIndex % 2) != 0) {
                        uch |= uch1;
                    } else {
                        uch |= (unsigned char)(uch1 << 4);
                    }
                    *(chptr + NibbleIndex++ / 2) = uch;
                    c = fetch();
                } else {
                    c = fetch();
                }
                break;

            case hex_sig_end:
                if (toupper(c) == 'P') {
                    hex_scan_state = hex_exp_start;
                    exp_digits++;
                    c = fetch();
                } else {
                    scan_state = finished;
                }
                break;

            case hex_exp_start:
                exp_digits++;
                if (c == '-') {
                    expsign = 1;
                } else if (c != '+') {
                    c = unfetch(c);
                    exp_digits--;
                }
                hex_scan_state = hex_leading_exp_digit;
                c = fetch();
                break;

            case hex_leading_exp_digit:
                if (!isdigit(c)) {
                    scan_state = failure;
                    break;
                }
                if (c == '0') {
                    exp_digits++;
                    hex_scan_state = hex_leading_exp_zeroes;
                    c = fetch();
                    break;
                }
                hex_scan_state = hex_exp_digit_loop;
                break;

            case hex_leading_exp_zeroes:
                if (c == '0') {
                    c = fetch();
                    break;
                }
                hex_scan_state = hex_exp_digit_loop;
                break;

            case hex_exp_digit_loop:
                if (!isdigit(c)) {
                    scan_state = finished;
                    break;
                }
                exponent = exponent * 10 + (c - '0');
                if (exp_value > 32767) {
                    *overflow = 1;
                }
                exp_digits++;
                c = fetch();
                break;
            }
        }
        break;
        }
    }

    if (scan_state != hex_state) {
        if (!final_state(scan_state)) {
            if (scan_state == exp_start || scan_state == leading_exp_digit || scan_state == frac_start || scan_state == sig_start || scan_state == start) {
                scan_state = failure;
            }
        }
        if (scan_state == failure) {
            *chars_scanned = 0;
            return 0.0;
        }
        if (c != EOF) {
            unfetch(c);
        }
        *chars_scanned = count + spaces;

        if (exp_negative) {
            exp_value = -exp_value;
        }
        {
            int n = d.sig.length;
            unsigned char* p = &d.sig.text[n];
            while (n-- && *--p == '0') {
                exp_adjust++;
            }
            d.sig.length = n + 1;
            if (d.sig.length == 0) {
                d.sig.text[d.sig.length++] = '0';
            }
        }
        if (exp_value < -32768 || exp_value > 32767) {
            *overflow = 1;
        }
        if (*overflow) {
            if (exp_negative) {
                return 0.0;
            } else {
                return sig_negative ? -HUGE_VAL : HUGE_VAL;
            }
        }
        d.exp = (short)(exp_value + exp_adjust);
        result = __dec2num(&d);
        if (result != 0.0 && result < DBL_MIN) {
            *overflow = 1;
        } else if (result > DBL_MAX) {
            *overflow = 1;
            result = HUGE_VAL;
        }
        if (sig_negative && (result != 0.0 || d.sig.text[0] == '0')) {
            result = -result;
        }
        return result;
    } else {
        unsigned long long mantissa_val = *uptr;
        long exp_val = expsign ? -(long)exponent : (long)exponent;
        if (c != EOF) {
            unfetch(c);
        }
        *chars_scanned = count + spaces;
        if (mantissa_val == 0) {
            result = 0.0;
        } else {
            int bit_shift = (int)intdigits * 4 - 64;
            result = ldexp((double)mantissa_val, (int)(exp_val + bit_shift));
        }
        if (sig_negative) {
            result = -result;
        }
        return result;
    }
}
