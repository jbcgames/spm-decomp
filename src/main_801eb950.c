#include <common.h>

extern "C" {

typedef struct Vec { f32 x, y, z; } Vec;

extern u8 *lbl_805ae9f8;

u8 *npcGetPartById(u8 *, s32);
f32 reviseAngle(f32);
f64 cos(f64);
f32 intplGetValue(s32, s32, s32, f32, f32);

void func_801eb950(u8 *wk);

void func_801eb950(u8 *wk) {
    u8 *npc = *(u8 **)(wk + 0);
    u8 *p6 = npcGetPartById(npc, 6);
    u8 *p1 = npcGetPartById(npc, 1);
    u8 *g;
    f32 dt;
    f32 t;
    u8 *p;

    npcGetPartById(npc, 9);
    npcGetPartById(npc, 10);
    npcGetPartById(npc, 11);
    npcGetPartById(npc, 12);

    g = lbl_805ae9f8;
    dt = *(f32 *)(*(u8 **)(g + 0) + 0x444);
    if (*(s32 *)(*(u8 **)(g + 0) + 0x53c) != 0) {
        dt = 0.0f;
    }

    *(f32 *)(g + 0x40c) += dt;
    *(f32 *)(g + 0x410) = *(f32 *)(g + 0x41c) * -(f32)cos((f64)(0.01745329238474369f * reviseAngle(360.0f * *(f32 *)(g + 0x40c) / *(f32 *)(g + 0x408))));
    *(f32 *)(g + 0x414) = 175.0f + *(f32 *)(g + 0x420) + *(f32 *)(g + 0x420) * -(f32)cos((f64)(0.01745329238474369f * reviseAngle(720.0f * *(f32 *)(g + 0x40c) / *(f32 *)(g + 0x408))));
    *(f32 *)(g + 0x418) = 0.0f;

    t = *(f32 *)(wk + 0xc);
    if (t < 0.075f) {
        *(f32 *)(p1 + 0x24) = intplGetValue(5, (s32)(1024.0f * t), 0x4c, 130.0f, 110.0f);
        *(Vec *)(p6 + 0x20) = *(Vec *)(lbl_805ae9f8 + 0x410);
        *(f32 *)(p6 + 0x24) += intplGetValue(5, (s32)(1024.0f * t), 0x4c, 0.0f, -20.0f);
    } else if (t < 0.15f) {
        t -= 0.075f;
        *(f32 *)(p1 + 0x24) = intplGetValue(0, (s32)(1024.0f * t), 0x4c, 110.0f, 130.0f);
        *(Vec *)(p6 + 0x20) = *(Vec *)(lbl_805ae9f8 + 0x410);
        *(f32 *)(p6 + 0x24) += intplGetValue(0, (s32)(1024.0f * t), 0x4c, -20.0f, 0.0f);
    } else {
        *(Vec *)(p6 + 0x20) = *(Vec *)(lbl_805ae9f8 + 0x410);
        *(s32 *)(wk + 0x18) = 1;
    }

    p1 = npcGetPartById(npc, 1);
    p = npcGetPartById(npc, 2);
    *(Vec *)(p + 0x20) = *(Vec *)(p1 + 0x20);
    *(f32 *)(p + 0x24) += 40.0f;

    p = npcGetPartById(npc, 3);
    *(Vec *)(p + 0x20) = *(Vec *)(p1 + 0x20);
    *(f32 *)(p + 0x24) += 20.0f;

    p = npcGetPartById(npc, 4);
    *(Vec *)(p + 0x20) = *(Vec *)(p1 + 0x20);

    p = npcGetPartById(npc, 5);
    *(Vec *)(p + 0x20) = *(Vec *)(p1 + 0x20);
    *(f32 *)(p + 0x24) += -20.0f;
}

}
