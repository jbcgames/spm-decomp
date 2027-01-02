#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern f32 intplGetValue(s32, s32, s32, f32, f32);
extern void func_801c2558(u8 *, void *);
extern u8 *npcGetPartById(u8 *, s32);
extern f32 reviseAngle(f32);
extern f64 sin(f64);
extern f64 cos(f64);
extern void func_801fcf88(s32, u8 *, Vec *, f32, f32);

void func_801fbd14(u8 *part, void *arg);

void func_801fbd14(u8 *part, void *arg) {
    u8 *npc = *(u8 **)(part + 0x388);
    u8 *w = *(u8 **)(npc + 0x518);
    if (w == NULL) {
        return;
    }

    if (*(s32 *)(w + 0x353c) != 0) {
        *(s32 *)(w + 0x3540) = (s32)intplGetValue(
            0, *(s32 *)(w + 0x3538), *(s32 *)(w + 0x353c),
            *(f32 *)(w + 0x3534), *(f32 *)(w + 0x3530));
        (*(s32 *)(w + 0x3538))++;
        if (*(s32 *)(w + 0x3538) > *(s32 *)(w + 0x353c)) {
            *(s32 *)(w + 0x353c) = 0;
        }
    }

    func_801c2558(part, arg);

    if (*(s32 *)(w + 8) != 0) {
        s32 idx = *(s32 *)(w + 0xc);
        *(f32 *)(w + 0x10 + idx * 0xc) = *(f32 *)(npc + 0x2a0);
        *(f32 *)(w + 0x14 + idx * 0xc) = *(f32 *)(npc + 0x2a4);
        *(f32 *)(w + 0x18 + idx * 0xc) = *(f32 *)(npc + 0x2a8);
        *(f32 *)(w + 0x2a90 + idx * 4) = *(f32 *)(w + 0x3674);
        if (*(s32 *)(npc + 0x2ec) == 0) {
            *(f32 *)(w + 0x1ff0 + idx * 4) = *(f32 *)(npc + 0xbc);
        } else {
            *(f32 *)(w + 0x1ff0 + idx * 4) = *(f32 *)(npc + 0xb4);
        }
    }

    for (s32 i = 2; i < 17; i++) {
        u8 *p = npcGetPartById(npc, i);
        s32 off = (i - 1) * *(s32 *)(w + 0x3540);
        *(s32 *)(w + 0x354c + (i - 2) * 4) = off;
        s32 idx = *(s32 *)(w + 0xc) + off;
        if (idx < 0) {
            idx += 680;
        }
        if (idx >= 680) {
            idx -= 680;
        }

        if (*(s32 *)(npc + 0x2ec) == 0) {
            *(f32 *)(p + 0xcc) = *(f32 *)(w + 0x1ff0 + idx * 4);
        } else {
            *(f32 *)(p + 0xc4) = *(f32 *)(w + 0x1ff0 + idx * 4);
        }

        *(f32 *)(p + 8) = *(f32 *)(w + 0x10 + idx * 0xc);
        *(f32 *)(p + 0xc) = *(f32 *)(w + 0x14 + idx * 0xc);
        *(f32 *)(p + 0x10) = *(f32 *)(w + 0x18 + idx * 0xc);

        if (*(s32 *)(npc + 0x2ec) == 0) {
            f32 s = (f32)sin(0.01745329238474369f * reviseAngle(*(f32 *)(w + 0x3668) - 180.0f));
            *(f32 *)(p + 8) += 5.0f * s;
            f32 c = (f32)cos(0.01745329238474369f * reviseAngle(*(f32 *)(w + 0x3668) - 180.0f));
            *(f32 *)(p + 0xc) += 5.0f * -c;
        } else {
            f32 s = (f32)sin(0.01745329238474369f * reviseAngle(*(f32 *)(w + 0x3668) - 180.0f));
            *(f32 *)(p + 0x10) -= 5.0f * s;
            f32 c = (f32)cos(0.01745329238474369f * reviseAngle(*(f32 *)(w + 0x3668) - 180.0f));
            *(f32 *)(p + 0xc) += 5.0f * -c;
        }

        if (*(s32 *)(npc + 0x2ec) == 0) {
            *(f32 *)(p + 0x10) -= 0.20000000298023224f * (f32)i + 0.5f;
        } else {
            *(f32 *)(p + 8) += 0.20000000298023224f * (f32)i;
        }

        func_801fcf88(1, npc, (Vec *)(p + 8), *(f32 *)(w + 0x2a90 + idx * 4), *(f32 *)(w + 0x1ff0 + idx * 4));
    }

    if (*(s32 *)(w + 8) != 0) {
        (*(s32 *)(w + 0xc))--;
        if (*(s32 *)(w + 0xc) < 0) {
            *(s32 *)(w + 0xc) = 679;
        }
    }
}

}
