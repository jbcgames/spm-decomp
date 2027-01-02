#include <common.h>

s32 func_801ff2fc(u8 *a0);
s32 func_801ff314(u8 *a0);
s32 func_801ff334(u8 *a0);
s32 func_801ff360(u8 *a0);
void func_801ff378(u8 *a0);

s32 func_801ff2fc(u8 *a0) {
    u8 *r4 = *(u8 **)(*(u8 **)(a0 + 0x168) + 0x518);
    *(s32 *)(r4 + 0x36c8) = 1;
    return 2;
}

s32 func_801ff314(u8 *a0) {
    u8 *r4 = *(u8 **)(*(u8 **)(a0 + 0x168) + 0x518);
    *(f32 *)(r4 + 0x36ec) = 0.0f;
    *(s32 *)(r4 + 0x36d8) = 1;
    return 2;
}

s32 func_801ff334(u8 *a0) {
    u8 *r3 = *(u8 **)(a0 + 0x168);
    u8 *r4 = *(u8 **)(r3 + 0x518);
    *(s32 *)(r4 + 8) = 0;
    if (*(s32 *)(r3 + 0x524) != 0) {
        *(s32 *)(r4 + 8) = 1;
    }
    return 2;
}

s32 func_801ff360(u8 *a0) {
    u8 *r4 = *(u8 **)(*(u8 **)(a0 + 0x168) + 0x518);
    *(s32 *)(r4 + 8) = 0;
    return 2;
}

void func_801ff378(u8 *a0) {
    *(u32 *)(a0 + 8) &= ~0x800U;
}
