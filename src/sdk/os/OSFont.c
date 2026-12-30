#include <common.h>

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

typedef struct OSFontHeader {
    u16 fontType;
    u16 firstChar;
    u16 lastChar;
    u16 invalChar;
    u16 ascent;
    u16 descent;
    u16 width;
    u16 leading;
    u16 cellWidth;
    u16 cellHeight;
    u32 sheetSize;
    u16 sheetFormat;
    u16 sheetColumn;
    u16 sheetRow;
    u16 sheetWidth;
    u16 sheetHeight;
    u16 widthTable;
    u32 sheetImage;
    u32 sheetFullSize;
    u8 c0;
    u8 c1;
    u8 c2;
    u8 c3;
} OSFontHeader;

typedef char *(*ParseStringFunc)(u16 encode, const char *string, OSFontHeader **fontData, s32 *code);

extern u16 lbl_804ea878[];
extern u16 lbl_804ea9f8[];
extern u16 lbl_805ae278;
extern ParseStringFunc lbl_805aeb48;
extern u32 lbl_805aeb4c;
extern OSFontHeader *lbl_805aeb50;
extern OSFontHeader *lbl_805aeb54;
extern const u16 lbl_805b7008;
extern const u16 lbl_805b700a;
extern const u16 lbl_805b700c;
extern const u16 lbl_805b700e;

extern BOOL __OSReadROM(void *buffer, s32 length, s32 offset);
extern const u8 *OSUTF8to32(const u8 *utf8, u32 *utf32);
extern const u16 *OSUTF16to32(const u16 *utf16, u32 *utf32);
extern u8 OSUTF32toANSI(u32 utf32);
extern u16 OSUTF32toSJIS(u32 utf32);

s32 GetFontCode(u16 encode, u32 c);
void Decode(u8 *src, u8 *dst);
u16 OSGetFontEncode(void);
u16 OSSetFontEncode(u16 encode);
u32 ReadFont(void *temp, u16 encode, OSFontHeader *fontData);
u32 OSLoadFont(OSFontHeader *fontData, void *temp);
char *ParseStringS(u16 encode, const char *string, OSFontHeader **fontData, s32 *code);
char *ParseStringW(u16 encode, const char *string, OSFontHeader **fontData, s32 *code);
char *OSGetFontTexel(const char *string, void *image, s32 pos, s32 stride, s32 *width);

static inline BOOL IsSJISLeadByte(u8 c) {
    return (c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC);
}

static inline BOOL IsSJISTrailByte(u32 c) {
    return c >= 0x40 && c <= 0xFC && c != 0x7F;
}

s32 GetFontCode(u16 encode, u32 c) {
    if (encode == 1) {
        if (c >= 0x20 && c <= 0xDF) {
            return lbl_804ea878[c - 0x20];
        }
        if (c > 0x889E && c <= 0x9872) {
            s32 hi = (s32)((c >> 8) & 0xFF);
            c &= 0xFF;
            hi -= 0x88;
            hi *= 0xBC;
            if (!IsSJISTrailByte(c)) {
                return 0;
            }
            c -= 0x40;
            if ((s32)c >= 0x40) {
                c -= 1;
            }
            return (s32)(hi + c + 0x2BE);
        }
        if (c >= 0x8140 && c < 0x879E) {
            s32 hi = (s32)((c >> 8) & 0xFF);
            c &= 0xFF;
            hi -= 0x81;
            hi *= 0xBC;
            if (!IsSJISTrailByte(c)) {
                return 0;
            }
            c -= 0x40;
            if ((s32)c >= 0x40) {
                c -= 1;
            }
            return lbl_804ea9f8[hi + c];
        }
    } else {
        if (c > 0x20 && c <= 0xFF) {
            return (s32)(c - 0x20);
        }
    }
    return 0;
}

void Decode(u8 *src, u8 *dst) {
    s32 size = *(s32 *)(src + 4);
    s32 linkOffset = *(s32 *)(src + 8);
    u8 *chunk = src + *(s32 *)(src + 12);
    u32 *code = (u32 *)(src + 16);
    s32 dstPos = 0;
    s32 bitCount = 0;
    u32 bits;

    do {
        if (bitCount == 0) {
            bits = *code++;
            bitCount = 32;
        }
        if (bits & 0x80000000) {
            dst[dstPos++] = *chunk++;
        } else {
            s32 link = (src[linkOffset] << 8) | src[linkOffset + 1];
            s32 dist = link & 0xFFF;
            s32 count = link >> 12;
            s32 copyPos = dstPos - dist;
            s32 i;
            linkOffset += 2;
            if (count == 0) {
                count = *chunk++ + 18;
            } else {
                count += 2;
            }
            for (i = 0; i < count; i++) {
                dst[dstPos++] = dst[copyPos++ - 1];
            }
        }
        bits <<= 1;
        bitCount--;
    } while (dstPos < size);
}

u16 OSGetFontEncode(void) {
    if (lbl_805ae278 != 0xFFFF) {
        return lbl_805ae278;
    }
    switch (*(s32 *)0x800000CC) {
        case 0:
            lbl_805ae278 = (u16)((*(volatile u16 *)0xCC00206E >> 1) & 1);
            break;
        case 1:
        case 2:
        default:
            lbl_805ae278 = 0;
            break;
    }
    lbl_805aeb48 = ParseStringS;
    return lbl_805ae278;
}

u16 OSSetFontEncode(u16 encode) {
    u16 prev = OSGetFontEncode();

    if (encode <= 5) {
        lbl_805ae278 = encode;
        if (encode >= 3 && encode <= 5) {
            lbl_805aeb48 = ParseStringW;
        }
    }
    return prev;
}

u32 ReadFont(void *temp, u16 encode, OSFontHeader *fontData) {
    u8 *p;
    s32 addr;
    s32 size;
    s32 chunk;
    u32 uncompressedSize;

    if (encode == 1) {
        addr = 0x1AFF00;
        size = 0x4D000;
        p = (u8 *)temp;
        while (size > 0) {
            chunk = (size > 0x100) ? 0x100 : size;
            size -= chunk;
            while (!__OSReadROM(p, chunk, addr)) {
            }
            addr += chunk;
            p += chunk;
        }
    } else {
        addr = 0x1FCF00;
        size = 0x3000;
        p = (u8 *)temp;
        while (size > 0) {
            chunk = (size > 0x100) ? 0x100 : size;
            size -= chunk;
            while (!__OSReadROM(p, chunk, addr)) {
            }
            addr += chunk;
            p += chunk;
        }
    }

    p = (u8 *)temp;
    if (p[0] == 'Y' && p[1] == 'a' && p[2] == 'y') {
        uncompressedSize = *(u32 *)(p + 4);
    } else {
        uncompressedSize = 0;
    }
    if (uncompressedSize == 0) {
        return 0;
    }

    Decode(p, (u8 *)fontData);

    if (encode == 1) {
        s32 code;
        u8 *sheet;
        s32 cellsPerSheet;
        s32 sheetIdx;
        s32 rem;
        s32 row;
        s32 col;
        s32 y;
        s32 x;
        u16 p0 = lbl_805b7008;
        u16 p1 = lbl_805b700a;
        u16 p2 = lbl_805b700c;
        u16 p3 = lbl_805b700e;

        code = GetFontCode(encode, 0x54);
        cellsPerSheet = fontData->sheetColumn * fontData->sheetRow;
        sheetIdx = code / cellsPerSheet;
        rem = code % cellsPerSheet;
        row = rem / fontData->sheetColumn;
        col = rem % fontData->sheetColumn;
        y = row * fontData->cellHeight;
        x = col * fontData->cellWidth;
        sheet = (u8 *)fontData + fontData->sheetImage + (sheetIdx * fontData->sheetSize) / 2;

        *(u16 *)(sheet + ((s32)((fontData->sheetWidth / 8) * 32) / 2) * ((y + 4) / 8) +
                 (x / 8) * 16 + ((y + 4) % 8) * 2 + ((x % 8) / 4)) = p0;
        *(u16 *)(sheet + ((s32)((fontData->sheetWidth / 8) * 32) / 2) * ((y + 5) / 8) +
                 (x / 8) * 16 + ((y + 5) % 8) * 2 + ((x % 8) / 4)) = p1;
        *(u16 *)(sheet + ((s32)((fontData->sheetWidth / 8) * 32) / 2) * ((y + 6) / 8) +
                 (x / 8) * 16 + ((y + 6) % 8) * 2 + ((x % 8) / 4)) = p2;
        *(u16 *)(sheet + ((s32)((fontData->sheetWidth / 8) * 32) / 2) * ((y + 7) / 8) +
                 (x / 8) * 16 + ((y + 7) % 8) * 2 + ((x % 8) / 4)) = p3;
    }

    return uncompressedSize;
}

u32 OSLoadFont(OSFontHeader *fontData, void *temp) {
    u32 size;

    switch (OSGetFontEncode()) {
        case 0:
            lbl_805aeb54 = fontData;
            size = ReadFont(temp, 0, fontData);
            break;
        case 1:
            lbl_805aeb50 = fontData;
            size = ReadFont(temp, 1, fontData);
            break;
        case 3:
        case 4:
        case 5:
            lbl_805aeb54 = fontData;
            size = ReadFont(temp, 0, fontData);
            if (size != 0) {
                lbl_805aeb50 = (OSFontHeader *)((u8 *)lbl_805aeb54 + size);
                size += ReadFont(temp, 1, lbl_805aeb50);
            }
            break;
        default:
            size = 0;
            break;
    }
    return size;
}

char *ParseStringS(u16 encode, const char *string, OSFontHeader **fontData, s32 *code) {
    OSFontHeader *font;
    u16 c = 0;

    switch (encode) {
        case 0:
            c = (u8)*string;
            font = lbl_805aeb54;
            if (c != 0) {
                string++;
            }
            break;
        case 1:
            c = (u8)*string;
            font = lbl_805aeb50;
            if (c != 0) {
                string++;
                if (IsSJISLeadByte((u8)c) && IsSJISTrailByte(*(const u8 *)string)) {
                    c = (u16)((c << 8) | (u8)*string++);
                }
            }
            break;
    }

    *fontData = font;
    *code = GetFontCode(encode, c);
    return (char *)string;
}

char *ParseStringW(u16 encode, const char *string, OSFontHeader **fontData, s32 *code) {
    u32 utf32 = 0;
    OSFontHeader *font;
    u16 c = 0;

    switch (encode) {
        case 0:
            c = (u8)*string;
            font = lbl_805aeb54;
            if (c != 0) {
                string++;
            }
            break;
        case 1:
            c = (u8)*string;
            font = lbl_805aeb50;
            if (c != 0) {
                string++;
                if (IsSJISLeadByte((u8)c) && IsSJISTrailByte(*(const u8 *)string)) {
                    c = (u16)((c << 8) | (u8)*string++);
                }
            }
            break;
        case 3:
            string = (const char *)OSUTF8to32((const u8 *)string, &utf32);
            break;
        case 4:
            string = (const char *)OSUTF16to32((const u16 *)string, &utf32);
            break;
        case 5:
            utf32 = *(const u32 *)string;
            if (utf32 != 0) {
                string += 4;
            }
            break;
    }

    if (utf32 != 0) {
        font = lbl_805aeb54;
        encode = 0;
        c = OSUTF32toANSI(utf32);
        if (c == 0 || (lbl_805aeb4c != 0 && utf32 <= 0x7F)) {
            c = OSUTF32toSJIS(utf32);
            if (c != 0) {
                encode = 1;
                font = lbl_805aeb50;
            }
        }
    }

    *fontData = font;
    *code = GetFontCode(encode, c);
    return (char *)string;
}

char *OSGetFontTexel(const char *string, void *image, s32 pos, s32 stride, s32 *width) {
    OSFontHeader *fontData;
    s32 code;
    u8 *sheet;
    s32 cellsPerSheet;
    s32 sheetIdx;
    s32 rem;
    s32 row;
    s32 col;
    s32 sy;
    s32 sx;
    s32 y;
    s32 x;
    s32 rowStride;
    u8 *cTable;

    string = lbl_805aeb48(OSGetFontEncode(), string, &fontData, &code);
    rowStride = ((stride * 4) / 8) * 32;
    cTable = &fontData->c0;
    cellsPerSheet = fontData->sheetColumn * fontData->sheetRow;
    sheetIdx = code / cellsPerSheet;
    rem = code % cellsPerSheet;
    row = rem / fontData->sheetColumn;
    col = rem % fontData->sheetColumn;
    sy = row * fontData->cellHeight;
    sx = col * fontData->cellWidth;
    sheet = (u8 *)fontData + fontData->sheetImage + (sheetIdx * fontData->sheetSize) / 2;

    for (y = 0; y < fontData->cellHeight; y++) {
        s32 ty = sy + y;
        s32 tyTile = ty / 8;
        s32 tyMod = ty % 8;
        u8 *dstRow = (u8 *)image + (y / 8) * rowStride;
        s32 dyOff = (y % 8) * 4;
        for (x = 0; x < fontData->cellWidth; x++) {
            s32 dx = pos + x;
            s32 tx = sx + x;
            u8 val = sheet[((s32)((fontData->sheetWidth / 8) * 32) / 2) * tyTile +
                           (tx / 8) * 16 + tyMod * 2 + ((tx % 8) / 4)];
            u8 idx = (u8)((val >> (6 - (tx % 4) * 2)) & 3);
            u8 pixel = cTable[idx];
            u8 *dst = dstRow + (dx / 8) * 32 + dyOff + ((dx % 8) / 2);
            *dst |= pixel & ((dx % 2) ? 0x0F : 0xF0);
        }
    }

    if (width != NULL) {
        *width = ((u8 *)fontData + fontData->widthTable)[code];
    }

    return (char *)string;
}
