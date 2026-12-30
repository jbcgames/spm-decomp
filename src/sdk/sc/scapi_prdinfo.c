#include <common.h>

extern int strcmp(const char *s1, const char *s2);

BOOL __SCF1(const char *type, char *buf, u32 sz);
u8 SCGetProductArea(void);

typedef struct SCProductAreaAndString {
    s8 area;
    char string[4];
} SCProductAreaAndString;

static const SCProductAreaAndString ProductAreaAndStringTbl[] = {
    { 0, "JPN" },
    { 1, "USA" },
    { 2, "EUR" },
    { 3, "AUS" },
    { 4, "BRA" },
    { 5, "TWN" },
    { 6, "KOR" },
    { 7, "HKG" },
    { 8, "ASI" },
    { 9, "LTN" },
    { 10, "SAF" },
    { -1, "" },
};

BOOL __SCF1(const char *type, char *buf, u32 sz) {
    u8 ptext;
    u8 *settings = (u8 *)0x80003800;
    BOOL found = 0;
    u32 key = 0x73B5DBFA;
    u32 typeOfs = 0;
    u32 bufOfs = 0;
    u32 settingsEnd = 0x100;
    u32 i;

    for (i = 0; i < settingsEnd; i++, key = (key >> 31) | (key << 1)) {
        ptext = settings[i];
        if (ptext != 0) {
            ptext ^= key;
            if (type[typeOfs] == 0 && ptext == '=') {
                found = 1;
                break;
            }
            if (((ptext ^ type[typeOfs]) & 0xDF) == 0) {
                typeOfs++;
            } else {
                typeOfs = 0;
            }
        }
    }

    if (found) {
        for (i++; i < settingsEnd && bufOfs < sz; i++) {
            key = (key >> 31) | (key << 1);
            ptext = settings[i];
            if (ptext != 0) {
                ptext ^= key;
                if (ptext == '\r' || ptext == '\n') {
                    ptext = 0;
                }
            }
            buf[bufOfs++] = (char)ptext;
            if (ptext == 0) {
                return 1;
            }
        }
    }

    return 0;
}

u8 SCGetProductArea(void) {
    u8 area;
    char buf[4];
    const SCProductAreaAndString *p = ProductAreaAndStringTbl;

    if (__SCF1("AREA", buf, sizeof(buf))) {
        while ((s8)(area = (u8)p->area) != -1) {
            if (strcmp(p->string, buf) == 0) {
                return area;
            }
            p++;
        }
    }
    return (u8)-1;
}
