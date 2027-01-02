#include <common.h>

extern void spsndSFXOff(s32);
extern void __memFree(s32, void *);
extern void effDelete(void *);
extern void func_801cc150(u8 *, u8 *, u8 *, s32, s32, s32);

void func_80211c00(u8 *n);
void func_80211c00(u8 *n) {
    if (*(s32 *)(n + 0x51c) != 0) {
        *(s32 *)(n + 0x51c) = 0;
        spsndSFXOff(*(s32 *)(n + 0x520));
    }
}

void func_80211c20(u8 *n);
void func_80211c20(u8 *n) {
    __memFree(1, *(void **)(n + 0x510));
}

void func_80211c30(u8 *n);
void func_80211c30(u8 *n) {
    if (*(void **)(n + 0x538) != 0) {
        effDelete(*(void **)(n + 0x538));
    }
}

void func_80211c44(u8 *a, u8 *b);
void func_80211c44(u8 *a, u8 *b) {
    *(s32 *)(a + 0x540) = 40;
    func_801cc150(a, b, b + 8, 0, *(s32 *)(b + 0x378), 0);
}
