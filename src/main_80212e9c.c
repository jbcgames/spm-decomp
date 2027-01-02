#include <common.h>

extern "C" {

typedef struct Vec { f32 x, y, z; } Vec;

extern u8 *lbl_805aea08;

u8 *npcIdToPtr(s32);
s32 evtCheckID(s32);
void *npcGetScript(u8 *, s32);
u8 *evtEntry(void *, s32, s32);
void func_802131d4(u8 *, u8 *, s32);
f32 reviseAngle(f32);
f32 func_801c38b4(u8 *);
f64 cos(f64);
f64 sin(f64);

s32 func_80212e9c(u8 *evt);

s32 func_80212e9c(u8 *evt) {
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 i;

    for (i = 0; i < 8; i++) {
        u8 *slot = lbl_805aea08 + 4 + i * 0x24;
        if (*(s32 *)(slot + 0) != 0) {
            u8 *child = npcIdToPtr(*(s32 *)(slot + 0));
            if (child != 0) {
                if (*(s32 *)(slot + 0x20) != 0 && evtCheckID(*(s32 *)(slot + 0x20)) == 0) {
                    u8 *e;
                    *(s32 *)(slot + 0x20) = 0;
                    e = evtEntry(npcGetScript(child, 1), 0, 0x20);
                    *(u8 **)(e + 0x168) = child;
                    *(s32 *)(child + 0x394) = *(s32 *)(e + 0x158);
                    *(s32 *)(child + 0x42c) = 0;
                    *(s32 *)(child + 0x428) = 0;
                }
                if ((*(u32 *)(child + 8) & 1) != 0) {
                    child = 0;
                } else if (*(s32 *)(child + 0x2f8) != 0 && *(s32 *)(child + 0x2f8) != 1) {
                    child = 0;
                }
                if (child == 0) {
                    *(s32 *)(slot + 0) = 0;
                    *(f32 *)(slot + 0x1c) = 0.0f;
                }
            }
        } else {
            if (*(s32 *)(lbl_805aea08 + 0) != 0 && *(s32 *)(npc + 0x2f8) == 1) {
                *(f32 *)(slot + 0x1c) += *(f32 *)(npc + 0x444);
                if (*(f32 *)(slot + 0x1c) >= 10.0f) {
                    *(f32 *)(slot + 0x1c) = 0.0f;
                    func_802131d4(npc, slot, i);
                }
            }
        }
    }

    if (*(s32 *)(lbl_805aea08 + 0) == 1) {
        for (i = 0; i < 8; i++) {
            u8 *base = lbl_805aea08 + i * 0x24;
            u8 *owner;
            f32 rSin;
            u8 *child;

            *(f32 *)(base + 0x18) = reviseAngle(90.0f * *(f32 *)(base + 0x1c) * *(f32 *)(npc + 0x444) + *(f32 *)(base + 0x18));
            if (*(f32 *)(base + 0x14) < 50.0f) {
                *(f32 *)(base + 0x14) = (f32)(*(f32 *)(base + 0x14) + 0.8999999761581421 * (*(f32 *)(npc + 0x444) * ((50.0 - *(f32 *)(base + 0x14)) * *(f32 *)(base + 0x1c))));
                if (*(f32 *)(base + 0x14) >= 50.0f) {
                    *(f32 *)(base + 0x14) = 50.0f;
                }
            }

            owner = *(u8 **)(lbl_805aea08 + 0x124);
            *(Vec *)(base + 8) = *(Vec *)(owner + 0x2a0);
            *(f32 *)(base + 0xc) += 0.5f * func_801c38b4(*(u8 **)(lbl_805aea08 + 0x124));
            *(f32 *)(base + 0xc) -= *(f32 *)(base + 0x14) * (f32)cos((f64)(0.01745329238474369f * *(f32 *)(base + 0x18)));
            rSin = *(f32 *)(base + 0x14) * (f32)sin((f64)(0.01745329238474369f * *(f32 *)(base + 0x18)));
            *(f32 *)(base + 8) += rSin * (f32)cos((f64)(0.01745329238474369f * *(f32 *)(npc + 0x3c4)));
            *(f32 *)(base + 0x10) -= rSin * (f32)sin((f64)(0.01745329238474369f * *(f32 *)(npc + 0x3c4)));

            child = npcIdToPtr(*(s32 *)(base + 4));
            if (child != 0) {
                *(f32 *)(child + 0xbc) = *(f32 *)(base + 0x18);
                *(f32 *)(child + 0xb8) = *(f32 *)(npc + 0x3c4);
            }
        }
    }

    return 0;
}

}
