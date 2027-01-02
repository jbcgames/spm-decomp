#include <common.h>

extern "C" {

extern u8 *gp;

void func_8024d508(u8 *wp);

void func_8024d508(u8 *wp) {
    s32 lim1 = (s32)(0.10000000149011612f * (f32)*(s32 *)(gp + 4));
    s32 lim2 = (s32)(0.20000000298023224f * (f32)*(s32 *)(gp + 4));
    *(s32 *)(wp + 0x3c) += 1;
    if (*(s32 *)(wp + 0x3c) >= lim1) {
        if (*(u8 *)(wp + 0x3a) != 0) {
            s32 slot;
            if (*(u8 *)(wp + 0x40) == 0) {
                slot = 0;
            } else if (*(u8 *)(wp + 0x5c) == 0) {
                slot = 1;
            } else if (*(u8 *)(wp + 0x78) == 0) {
                slot = 2;
            } else {
                slot = 3;
            }
            if (slot >= 3) {
                *(s32 *)(wp + 0x3c) = lim1;
            } else {
                u8 *p = wp + slot * 0x1c;
                *(s32 *)(p + 0x44) = 0;
                *(f32 *)(p + 0x48) = *(f32 *)(wp + 0x20);
                *(f32 *)(p + 0x4c) = *(f32 *)(wp + 0x24);
                *(f32 *)(p + 0x50) = *(f32 *)(wp + 0x34);
                *(f32 *)(p + 0x54) = *(f32 *)(wp + 0x30);
                *(u8 *)(p + 0x58) = *(u8 *)(wp + 0x39);
                *(u8 *)(p + 0x40) = 1;
            }
        }
        *(s32 *)(wp + 0x3c) = 0;
    }
    if (*(u8 *)(wp + 0x40) != 0) {
        *(s32 *)(wp + 0x44) += 1;
        if (*(s32 *)(wp + 0x44) >= lim2) {
            *(u8 *)(wp + 0x40) = 0;
        }
    }
    if (*(u8 *)(wp + 0x5c) != 0) {
        *(s32 *)(wp + 0x60) += 1;
        if (*(s32 *)(wp + 0x60) >= lim2) {
            *(u8 *)(wp + 0x5c) = 0;
        }
    }
    if (*(u8 *)(wp + 0x78) != 0) {
        *(s32 *)(wp + 0x7c) += 1;
        if (*(s32 *)(wp + 0x7c) >= lim2) {
            *(u8 *)(wp + 0x78) = 0;
        }
    }
}

} // extern "C"
