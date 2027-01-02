#include <common.h>

extern "C" {

typedef struct Rel55ca4Pair {
    s32 key;
    s32 val;
} Rel55ca4Pair;

typedef struct Rel55ca4Arr9 {
    Rel55ca4Pair items[9];
} Rel55ca4Arr9;

typedef struct Rel55ca4Arr10 {
    Rel55ca4Pair items[10];
} Rel55ca4Arr10;

extern u8 * lbl_80f65bcc;
extern const Rel55ca4Arr9 lbl_80cf2490;
extern const Rel55ca4Arr10 lbl_80cf24d8;
extern const Rel55ca4Arr9 lbl_80cf2528;
extern const char lbl_80cf25bc[];

s32 irand(s32 max);
void qqsort(void * base, u32 nitems, u32 size, s32 (*cmp)(const void *, const void *));
void __assert2(const char * file, s32 line, const char * cond, const char * msg, ...);

s32 func_80c9b5a0(const void * a, const void * b);
void func_80c9b5b0(void);

s32 func_80c9b5a0(const void * a, const void * b) {
    return *(const s32 *)a - *(const s32 *)b;
}

void func_80c9b5b0(void) {
    s32 idx = 0;
    s32 i;
    Rel55ca4Arr9 a1;
    Rel55ca4Arr10 a2;
    Rel55ca4Arr9 a3;

    *(s32 *)(lbl_80f65bcc + 0x1498 + idx * 4) = 6;
    idx++;

    a1 = lbl_80cf2490;
    for (i = 0; i < 9; i++) {
        a1.items[i].key = irand(1000);
    }
    qqsort(a1.items, 9, sizeof(Rel55ca4Pair), func_80c9b5a0);
    for (i = 0; i < 9; i++) {
        *(s32 *)(lbl_80f65bcc + 0x1498 + idx * 4) = a1.items[i].val;
        idx++;
    }

    a2 = lbl_80cf24d8;
    for (i = 0; i < 10; i++) {
        a2.items[i].key = irand(1000);
    }
    qqsort(a2.items, 10, sizeof(Rel55ca4Pair), func_80c9b5a0);
    for (i = 0; i < 10; i++) {
        *(s32 *)(lbl_80f65bcc + 0x1498 + idx * 4) = a2.items[i].val;
        idx++;
    }

    a3 = lbl_80cf2528;
    for (i = 0; i < 9; i++) {
        a3.items[i].key = irand(1000);
    }
    qqsort(a3.items, 9, sizeof(Rel55ca4Pair), func_80c9b5a0);
    for (i = 0; i < 9; i++) {
        *(s32 *)(lbl_80f65bcc + 0x1498 + idx * 4) = a3.items[i].val;
        idx++;
    }

    *(s32 *)(lbl_80f65bcc + 0x1498 + idx * 4) = 0x10;
    idx++;

    if (idx > 30) {
        __assert2(lbl_80cf25bc + 0x19f, 0x806, lbl_80cf25bc + 0x1a8, lbl_80cf25bc + 0x1bf);
    }
}

}
