typedef unsigned long size_t;

extern void __copy_longs_aligned(void* dst, const void* src, unsigned long n);
extern void __copy_longs_rev_aligned(void* dst, const void* src, unsigned long n);
extern void __copy_longs_unaligned(void* dst, const void* src, unsigned long n);
extern void __copy_longs_rev_unaligned(void* dst, const void* src, unsigned long n);

void* memmove(void* dst, const void* src, size_t len) {
    const char* csrc;
    char* cdst;
    int reverse = ((unsigned int)src < (unsigned int)dst);

    if (len >= 32) {
        if ((((unsigned int)dst ^ (unsigned int)src) & 3) != 0) {
            if (!reverse) {
                __copy_longs_unaligned(dst, src, len);
            } else {
                __copy_longs_rev_unaligned(dst, src, len);
            }
        } else {
            if (!reverse) {
                __copy_longs_aligned(dst, src, len);
            } else {
                __copy_longs_rev_aligned(dst, src, len);
            }
        }
        return dst;
    }

    if (!reverse) {
        csrc = (const char*)src - 1;
        cdst = (char*)dst - 1;
        len++;
        while (--len > 0) {
            *++cdst = *++csrc;
        }
    } else {
        csrc = (const char*)src + len;
        cdst = (char*)dst + len;
        len++;
        while (--len > 0) {
            *--cdst = *--csrc;
        }
    }

    return dst;
}

void* memchr(const void* src, int val, size_t n) {
    const unsigned char* p;
    unsigned long v = (val & 0xFF);

    for (p = (const unsigned char*)src - 1, n++; --n;) {
        if (*++p == v) {
            return (void*)p;
        }
    }
    return 0;
}

void* __memrchr(const void* src, int val, size_t n) {
    const unsigned char* p;
    unsigned long v = (val & 0xFF);

    for (p = (const unsigned char*)src + n, n++; --n;) {
        if (*--p == v) {
            return (void*)p;
        }
    }
    return 0;
}

int memcmp(const void* src1, const void* src2, size_t n) {
    const unsigned char* p1;
    const unsigned char* p2;

    for (p1 = (const unsigned char*)src1 - 1, p2 = (const unsigned char*)src2 - 1, n++; --n;) {
        if (*++p1 != *++p2) {
            return (*p1 < *p2) ? -1 : 1;
        }
    }
    return 0;
}
