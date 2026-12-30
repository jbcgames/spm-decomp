#include "MetroTRK/trk.h"

void TRK_fill_mem(void* dst, int val, ui32 size) {
    ui32 v = (ui8)val;
    ui32 i;
    ui8* cpd = ((ui8*)dst) - 1;
    ui32* lpd;

    if (size >= 32) {
        i = (~(ui32)cpd) & 3;
        if (i) {
            size -= i;
            do {
                *++cpd = v;
            } while (--i);
        }

        if (v) {
            v |= (v << 24) | (v << 16) | (v << 8);
        }

        lpd = (ui32*)(cpd + 1) - 1;

        i = size >> 5;
        if (i) {
            do {
                *++lpd = v;
                *++lpd = v;
                *++lpd = v;
                *++lpd = v;
                *++lpd = v;
                *++lpd = v;
                *++lpd = v;
                *++lpd = v;
            } while (--i);
        }

        i = (size & 31) >> 2;
        if (i) {
            do {
                *++lpd = v;
            } while (--i);
        }

        cpd = ((ui8*)(lpd + 1)) - 1;
        size &= 3;
    }

    if (size) {
        do {
            *++cpd = v;
        } while (--size);
    }
}

ui32 TRK_strlen(const char* str) {
    ui32 len = (ui32)-1;
    ui8* p = (ui8*)str - 1;

    do {
        len++;
    } while (*++p);

    return len;
}
