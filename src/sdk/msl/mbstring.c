#include "msl_internal.h"

struct __locale_ctype {
    char* name;
    unsigned short* ctype_map_ptr;
    unsigned char* upper_map_ptr;
    unsigned char* lower_map_ptr;
    unsigned char* lower_map_ptr2;
    void* decode_mb;
    void* encode_wc;
    void* pad;
    int (*decode_mb_fn)(wchar_t*, const char*, size_t);
    int (*encode_wc_fn)(char*, wchar_t);
};

struct __locale {
    struct __locale* next_locale;
    char locale_name[48];
    void* collate_cmpt_ptr;
    struct __locale_ctype* ctype_cmpt_ptr;
};

extern struct __locale _current_locale;

int mbtowc(wchar_t* pwc, const char* s, size_t n) {
    return (*_current_locale.ctype_cmpt_ptr->decode_mb_fn)(pwc, s, n);
}

int func_8025a754(wchar_t* pwc, const char* s, size_t n) {
    if (!s) {
        return 0;
    }
    if (!n) {
        return -1;
    }
    if (pwc) {
        *pwc = (unsigned char)*s;
    }
    if (!*s) {
        return 0;
    }
    return 1;
}

int __wctomb_noconv(char* s, wchar_t wchar) {
    if (!s) {
        return 0;
    }
    *s = (char)wchar;
    return 1;
}

size_t wcstombs(char* s, const wchar_t* pwcs, size_t n) {
    int result;
    size_t chars_written = 0;
    char temp[3];
    wchar_t* source;

    if (!s || !pwcs) {
        return 0;
    }

    source = (wchar_t*)pwcs;
    while (chars_written <= n) {
        if (!*source) {
            *(s + chars_written) = '\0';
            break;
        } else {
            result = (*_current_locale.ctype_cmpt_ptr->encode_wc_fn)(temp, *source++);
            if ((chars_written + result) <= n) {
                extern char* strncpy(char*, const char*, size_t);
                strncpy(s + chars_written, temp, result);
                chars_written += result;
            } else {
                break;
            }
        }
    }
    return chars_written;
}
