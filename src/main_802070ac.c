#include <common.h>

extern "C" {

#define FLOAT(x) ((s32)(1024.0f * (x)) - 240000000)
#define UNFLOAT(v) ((f32)((v) + 240000000) / 1024.0f)

extern u8 *npcGetPartById(u8 *, s32);
extern f32 evtGetFloat(u8 *, s32);
extern f64 sin(f64);

s32 func_802070ac(u8 *evt, s32 isFirst);

s32 func_802070ac(u8 *evt, s32 isFirst) {
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *part = npcGetPartById(npc, 1);

    if (isFirst) {
        *(s32 *)(npc + 0x568) = 0;
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
        *(f32 *)(npc + 0x440) = 0.0f;
        *(s32 *)(npc + 0x41c) = 0;
        *(s32 *)(npc + 0x418) = 0;
        *(f32 *)(npc + 0x494) = evtGetFloat(evt, args[0]) / 1000.0f;
        *(u32 *)(npc + 8) &= ~8;
        *(s32 *)(evt + 0xc0) = FLOAT(*(f32 *)(npc + 0xe4));
        *(s32 *)(evt + 0xc4) = FLOAT(*(f32 *)(npc + 0xe8));
        *(s32 *)(evt + 0xc8) = FLOAT(*(f32 *)(npc + 0x2a4));
        *(s32 *)(evt + 0xcc) = FLOAT(*(f32 *)(part + 0x3c));
        *(s32 *)(evt + 0xd0) = FLOAT(*(f32 *)(part + 0x40));
        *(s32 *)(evt + 0xd4) = FLOAT(*(f32 *)(part + 0x24));
    }

    f32 t = *(f32 *)(npc + 0x440) / *(f32 *)(npc + 0x494);
    f32 s = (f32)sin(3.1415927410125732f * t);

    *(f32 *)(npc + 0xe4) = 1.0f + s;
    *(f32 *)(npc + 0xe8) = 1.0f - 0.5f * s;
    *(f32 *)(npc + 0x2a4) = UNFLOAT(*(s32 *)(evt + 0xc8)) - *(f32 *)(npc + 0x39c) * (0.5f * s);
    *(f32 *)(part + 0x3c) = UNFLOAT(*(s32 *)(evt + 0xcc)) * *(f32 *)(npc + 0xe4);
    *(f32 *)(part + 0x40) = UNFLOAT(*(s32 *)(evt + 0xd0)) * *(f32 *)(npc + 0xe8);
    *(f32 *)(part + 0x24) = UNFLOAT(*(s32 *)(evt + 0xd4)) + *(f32 *)(npc + 0x39c) * (0.5f * s);

    if (t >= 1.0f) {
        *(f32 *)(npc + 0xe4) = UNFLOAT(*(s32 *)(evt + 0xc0));
        *(f32 *)(npc + 0xe8) = UNFLOAT(*(s32 *)(evt + 0xc4));
        *(f32 *)(npc + 0x2a4) = UNFLOAT(*(s32 *)(evt + 0xc8));
        *(f32 *)(part + 0x3c) = UNFLOAT(*(s32 *)(evt + 0xcc));
        *(f32 *)(part + 0x40) = UNFLOAT(*(s32 *)(evt + 0xd0));
        *(f32 *)(part + 0x24) = UNFLOAT(*(s32 *)(evt + 0xd4));
        *(u32 *)(npc + 8) |= 8;
        return 2;
    }
    return 0;
}

}
