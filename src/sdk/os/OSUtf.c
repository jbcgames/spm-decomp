#include <common.h>

extern const u16 *lbl_804f6f68[];

static const u16 ansiTable[32] = {
    0x20ac, 0x0000, 0x201a, 0x0192, 0x201e, 0x2026, 0x2020, 0x2021,
    0x02c6, 0x2030, 0x0160, 0x2039, 0x0152, 0x0000, 0x017d, 0x0000,
    0x0000, 0x2018, 0x2019, 0x201c, 0x201d, 0x2022, 0x2013, 0x2014,
    0x02dc, 0x2122, 0x0161, 0x203a, 0x0153, 0x0000, 0x017e, 0x0178,
};

const u8 *OSUTF8to32(const u8 *utf8, u32 *utf32);
const u16 *OSUTF16to32(const u16 *utf16, u32 *utf32);
u8 OSUTF32toANSI(u32 utf32);
u16 OSUTF32toSJIS(u32 utf32);

const u8 *OSUTF8to32(const u8 *utf8, u32 *utf32) {
    u32 c = 0;
    s32 len = 0;
    s32 i;

    c = *utf8;
    if (c != 0) {
        utf8++;
    }

    if ((c & 0x80) == 0) {
        len = 0;
    } else if ((c & 0xE0) == 0xC0) {
        c &= 0x1F;
        len = 1;
    } else if ((c & 0xF0) == 0xE0) {
        c &= 0x0F;
        len = 2;
    } else if ((c & 0xF8) == 0xF0) {
        c &= 0x07;
        len = 3;
    } else {
        return NULL;
    }

    for (i = 0; i < len; i++) {
        u8 b = *utf8++;
        c <<= 6;
        if ((b & 0xC0) != 0x80) {
            return NULL;
        }
        c |= b & 0x3F;
    }

    if (c <= 0x7F) {
        if (len != 0) {
            return NULL;
        }
    } else if (c <= 0x7FF) {
        if (len != 1) {
            return NULL;
        }
    } else if (c <= 0xFFFF) {
        if (len != 2) {
            return NULL;
        }
    }

    if (c >= 0xD800 && c <= 0xDFFF) {
        return NULL;
    }

    *utf32 = c;
    return utf8;
}

const u16 *OSUTF16to32(const u16 *utf16, u32 *utf32) {
    u32 c;
    u16 w1 = *utf16;

    if (w1 != 0) {
        utf16++;
    }

    if (w1 < 0xD800 || w1 > 0xDFFF) {
        c = w1;
    } else if (w1 <= 0xDBFF) {
        u16 w2 = *utf16++;
        if (w2 < 0xDC00 || w2 > 0xDFFF) {
            return NULL;
        }
        c = ((u32)(w1 & 0x3FF) << 10) + (w2 & 0x3FF) + 0x10000;
    } else {
        return NULL;
    }

    *utf32 = c;
    return utf16;
}

u8 OSUTF32toANSI(u32 utf32) {
    if (utf32 > 0xFF) {
        return 0;
    }
    if (utf32 < 0x80 || utf32 > 0x9F) {
        return (u8)utf32;
    }
    if (utf32 >= 0x152 && utf32 <= 0x2122) {
        s32 i;
        for (i = 0; i < 32; i++) {
            if (utf32 == ansiTable[i]) {
                return (u8)(i + 0x80);
            }
        }
    }
    return 0;
}

u16 OSUTF32toSJIS(u32 utf32) {
    const u16 *sub;
    if (utf32 >= 0x10000) {
        return 0;
    }
    sub = lbl_804f6f68[(utf32 >> 8) & 0xFF];
    if (sub != NULL) {
        return sub[utf32 & 0xFF];
    }
    return 0;
}
