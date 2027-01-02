#include <common.h>

extern "C" {

typedef struct Vec3_7730 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_7730;

typedef struct Npc80207730 {
    u8 pad_00[0x2a0];
    Vec3_7730 pos;   // 0x2a0
    u8 pad_2ac[0x108];
    f32 angle;       // 0x3b4
    u8 pad_3b8[0x150];
    s32 dir;         // 0x508
    u8 pad_50c[0xc];
    s32 unk_518;     // 0x518
    s32 unk_51c;     // 0x51c
    s32 unk_520;     // 0x520
    s32 unk_524;     // 0x524
    s32 unk_528;     // 0x528
    s32 unk_52c;     // 0x52c
} Npc80207730;

typedef struct Evt80207730 {
    u8 pad_00[0x14];
    s32 * pCurData;     // 0x14
    u8 pad_18[0x150];
    Npc80207730 * npc;  // 0x168
} Evt80207730;

extern s32 evtGetValue(Evt80207730 * evt, s32 expr);
extern void evtSetFloat(Evt80207730 * evt, s32 expr, f32 val);
extern f32 frand(f32 max);

s32 func_80207730(Evt80207730 * evt);

s32 func_80207730(Evt80207730 * evt) {
    s32 * args = evt->pCurData;
    Npc80207730 * npc = evt->npc;
    s32 mode = evtGetValue(evt, args[0]);
    Vec3_7730 pos = npc->pos;
    Vec3_7730 delta = { 0.0f, 0.0f, 0.0f };

    switch (mode) {
        case 0:
            npc->angle = 270.0f;
            npc->dir = -1;
            delta.x = __fabsf((f32)npc->unk_518 - pos.x);
            delta.x = frand(delta.x);
            delta.x *= -1.0f;
            break;
        case 1:
            npc->angle = 90.0f;
            npc->dir = 1;
            delta.x = __fabsf((f32)npc->unk_524 - pos.x);
            delta.x = frand(delta.x);
            break;
        case 2:
            delta.y = __fabsf((f32)npc->unk_51c - pos.y);
            delta.y = frand(delta.y);
            break;
        case 3:
            delta.y = __fabsf((f32)npc->unk_528 - pos.y);
            delta.y = frand(delta.y);
            delta.y *= -1.0f;
            break;
        case 4:
            npc->angle = 270.0f;
            npc->dir = -1;
            delta.z = __fabsf((f32)npc->unk_520 - pos.z);
            delta.z = frand(delta.z);
            delta.y *= -1.0f;
            break;
        case 5:
            npc->angle = 90.0f;
            npc->dir = 1;
            delta.z = __fabsf((f32)npc->unk_52c - pos.z);
            delta.z = frand(delta.z);
            break;
    }

    pos.x += delta.x;
    pos.y += delta.y;
    pos.z += delta.z;
    evtSetFloat(evt, args[1], pos.x);
    evtSetFloat(evt, args[2], pos.y);
    evtSetFloat(evt, args[3], pos.z);
    return 2;
}

}
