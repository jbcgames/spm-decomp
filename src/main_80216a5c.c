#include <common.h>

extern "C" {

typedef struct Vec {
    f32 x, y, z;
} Vec;

extern f32 evtGetFloat(u8 *, s32);
extern void evtSetValue(u8 *, s32, s32);
extern f32 angleABf(f32, f32, f32, f32);
extern f32 distABf(f32, f32, f32, f32);
extern s32 func_80216e50(u8 *, u8 *, Vec *);
extern f32 func_801c38a4(u8 *);
extern f64 sin(f64);
extern f64 cos(f64);

s32 func_80216a5c(u8 *evt, s32 isFirst);

s32 func_80216a5c(u8 *evt, s32 isFirst) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 tx = evtGetFloat(evt, args[0]);
    f32 tz = evtGetFloat(evt, args[1]);
    f32 spd = evtGetFloat(evt, args[2]);
    s32 outVar = args[3];
    u8 buf[0x44];

    if (isFirst) {
        *(s32 *)(npc + 0x42c) = 0;
        *(s32 *)(npc + 0x428) = 0;
        *(f32 *)(npc + 0x440) = 0.0f;
        *(f32 *)(npc + 0x494) = 0.0f;
        *(s32 *)(npc + 0x540) = (s32)spd;
        *(f32 *)(npc + 0x3b4) = angleABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8), tx, tz);
        *(f32 *)(evt + 0x74) = distABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8), tx, tz);
        *(f32 *)(evt + 0x78) = 0.0f;
        *(f32 *)(evt + 0x7c) = 0.0f;
    }

    if (!func_80216e50(npc, buf, (Vec *)0)) {
        Vec p;
        f32 w;
        *(s32 *)(npc + 0x540) = 0;
        evtSetValue(evt, outVar, 1);
        p.x = *(f32 *)(npc + 0x2a0);
        p.y = *(f32 *)(npc + 0x2a4);
        p.z = *(f32 *)(npc + 0x2a8);
        w = func_801c38a4(npc);
        if (*(s32 *)(npc + 0x2ec) == 0) {
            p.x -= 0.3f * ((f32)*(s32 *)(npc + 0x508) * w);
        } else {
            p.z -= 0.3f * ((f32)*(s32 *)(npc + 0x508) * w);
        }
        if (!func_80216e50(npc, buf, &p)) {
            evtSetValue(evt, outVar, 5);
        }
        return 2;
    }

    if (*(s32 *)(npc + 0x408) != 0) {
        *(s32 *)(npc + 0x540) = 0;
        evtSetValue(evt, outVar, 2);
        return 2;
    }

    if (*(u32 *)(npc + 0x46c) & 8) {
        *(u32 *)(npc + 0x46c) &= ~8;
        *(s32 *)(npc + 0x540) = 0;
        evtSetValue(evt, outVar, 3);
        return 2;
    }

    if (*(f32 *)(evt + 0x74) <= distABf(0.0f, 0.0f, *(f32 *)(evt + 0x78), *(f32 *)(evt + 0x7c))) {
        evtSetValue(evt, outVar, 0);
        return 2;
    }

    *(f32 *)(npc + 0x3f0) = *(f32 *)(npc + 0x444) * ((f32)*(s32 *)(npc + 0x540) * (f32)sin(0.017453292519943295 * (f64)*(f32 *)(npc + 0x3b4)));
    *(f32 *)(npc + 0x3f4) = 0.0f;
    *(f32 *)(npc + 0x3f8) = *(f32 *)(npc + 0x444) * ((f32)*(s32 *)(npc + 0x540) * -(f32)cos(0.017453292519943295 * (f64)*(f32 *)(npc + 0x3b4)));
    *(f32 *)(evt + 0x78) = *(f32 *)(npc + 0x3f0);
    *(f32 *)(evt + 0x7c) = *(f32 *)(npc + 0x3f8);
    return 0;
}

}
