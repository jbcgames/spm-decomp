#include <common.h>

extern void effSoftDelete(void *);
extern void func_801c2558(u8 *p, s32 a1);

void func_80222274(u8 *p);
void func_80222274(u8 *p) { effSoftDelete(*(void **)(p + 0x510)); }

void func_8022227c(u8 *p, s32 a1);
void func_8022227c(u8 *p, s32 a1) {
    u8 *n = *(u8 **)(p + 0x388);
    *(f32 *)(p + 0x24) = 0.0f;
    if (*(s32 *)(n + 0x524) != 0) {
        *(f32 *)(p + 0x24) = -*(f32 *)(p + 0x40);
    }
    func_801c2558(p, a1);
}

s32 func_802222a4(void);
s32 func_802222a4(void) { return 2; }
