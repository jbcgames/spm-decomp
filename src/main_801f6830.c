#include <common.h>

extern void func_801e46a4(void);
extern u8 lbl_80472840[];
extern void func_801c2558(u8 *p, s32 a1);

s32 func_801f6830(u8 *evt);
s32 func_801f6830(u8 *evt) {
    u8 *n = *(u8 **)(evt + 0x168);
    if (*(s32 *)(n + 0x57c) == 220) {
        *(s32 *)(n + 0x57c) = 300;
        *(s32 *)(n + 0x580) = 300;
    }
    *(void **)(n + 0x6d4) = (void *)func_801e46a4;
    return 2;
}

void func_801f6860(u8 *p, s32 a1);
void func_801f6860(u8 *p, s32 a1) {
    *(f32 *)(p + 0x20) = *(f32 *)(lbl_80472840 + 0x3c);
    *(f32 *)(p + 0x24) = *(f32 *)(lbl_80472840 + 0x40);
    *(f32 *)(p + 0x28) = *(f32 *)(lbl_80472840 + 0x44);
    switch (*(s32 *)(*(u8 **)(p + 0x388) + 0x10c)) {
    case 0:
    case 1:
    case 2:
        *(f32 *)(p + 0x24) += 6.0f;
        break;
    }
    func_801c2558(p, a1);
}
