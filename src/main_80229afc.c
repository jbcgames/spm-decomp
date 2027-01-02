#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern u8 *lbl_805aea10;
extern u8 lbl_804c6ab0[];
extern u8 *npcGetPartById(u8 *, s32);
extern void func_80229f84(u8 *, u8 *);
extern f32 dispCalcZ(const Vec *);
extern void dispEntry(s32, s32, void *, void *, f32);
extern void func_8022a6a0(s32, void *);

s32 func_80229afc(u8 *evt, s32 isFirst);

s32 func_80229afc(u8 *evt, s32 isFirst) {
    (void)evt;
    u8 *part2 = npcGetPartById(*(u8 **)(lbl_805aea10 + 0x20), 2);
    if (isFirst) {
        u8 *w = lbl_805aea10 + 0x644;
        u8 *p2 = npcGetPartById(*(u8 **)(lbl_805aea10 + 0x20), 2);
        *(s32 *)(w + 0x360) = 0;
        for (s32 i = 0; i < 18; i++) {
            u8 *slot = w + i * 0x30;
            u8 *tbl = lbl_804c6ab0 + 0xbe8 + i * 0x20;
            *(s32 *)(slot + 4) = 0;
            *(f32 *)(slot + 8) = *(f32 *)(p2 + 8);
            *(f32 *)(slot + 0xc) = *(f32 *)(p2 + 0xc);
            *(f32 *)(slot + 0x10) = *(f32 *)(p2 + 0x10);
            *(f32 *)(slot + 0x14) = 0.0f;
            Vec zero = {0.0f, 0.0f, 0.0f};
            *(f32 *)(slot + 0x18) = zero.x;
            *(f32 *)(slot + 0x1c) = zero.y;
            *(f32 *)(slot + 0x20) = zero.z;
            *(f32 *)(slot + 0x20) = *(f32 *)(tbl + 0x18);
            *(s32 *)(slot + 0x24) = *(s32 *)(tbl + 0x1c);
        }
    }

    u8 *npc = *(u8 **)(lbl_805aea10 + 0x20);
    u8 *w = lbl_805aea10 + 0x644;
    if ((*(u32 *)(npc + 8) & 1) == 0) {
        return 2;
    }

    if (*(s32 *)(w + 0x360) == 0) {
        func_80229f84(npc, w);
        s32 active = 0;
        for (s32 i = 0; i < 18; i++) {
            s32 st = *(s32 *)(w + i * 0x30 + 4);
            if (st == 1 || st == 2 || st == 9 || st == 10) {
                active = 1;
                break;
            }
        }

        if (active) {
            u8 *owner = *(u8 **)(part2 + 0x388);
            *(u8 **)(owner + 0x6f4) = lbl_804c6ab0 + 0x2a0;
            *(u8 **)(part2 + 0x4c) = lbl_804c6ab0 + 0x2a0;
        } else {
            u8 *owner = *(u8 **)(part2 + 0x388);
            *(u8 **)(owner + 0x6f4) = lbl_804c6ab0 + 0x288;
            *(u8 **)(part2 + 0x4c) = lbl_804c6ab0 + 0x288;
        }

        f32 scale = 20.0f * *(f32 *)(w + 0x14) + 40.0f;
        *(f32 *)(part2 + 0x44) = scale;
        *(f32 *)(part2 + 0x40) = scale;
        *(f32 *)(part2 + 0x3c) = scale;
        f32 off = 0.5f * (20.0f * (1.0f - *(f32 *)(w + 0x14)));
        f32 y = 30.0f - off;
        *(f32 *)(part2 + 0x24) = off;
        *(f32 *)(part2 + 0xa4) = y;
        u8 *part3 = npcGetPartById(*(u8 **)(lbl_805aea10 + 0x20), 3);
        *(f32 *)(part3 + 0x24) = y;
    }

    if ((*(u32 *)(w + 0x364) & 2) == 0) {
        dispEntry(5, 4, (void *)func_8022a6a0, NULL, dispCalcZ((const Vec *)(*(u8 **)(lbl_805aea10 + 0x20) + 0x2a0)));
    } else {
        dispEntry(9, 4, (void *)func_8022a6a0, NULL, dispCalcZ((const Vec *)(*(u8 **)(lbl_805aea10 + 0x20) + 0x2a0)));
    }

    return 0;
}

}
