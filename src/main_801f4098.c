#include <common.h>

extern "C" {

typedef struct { f32 x, y, z; } Vec;

extern u8 *marioGetPtr(void);
extern void PSVECSubtract(const Vec *a, const Vec *b, Vec *ab);
extern void PSVECNormalize(const Vec *src, Vec *dst);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_801f4098(u8 *evt, s32 isFirst);

s32 func_801f4098(u8 *evt, s32 isFirst) {
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 v0 = args[0];
    s32 v1 = args[1];
    s32 v2 = args[2];
    s32 v3 = args[3];
    s32 v4 = args[4];
    u8 *mario = marioGetPtr();
    f32 speed = 200.0f;
    f32 dur = 20.0f;
    if (isFirst != 0) {
        Vec dir;
        PSVECSubtract((const Vec *)(mario + 0x5c), (const Vec *)(npc + 0x2a0), &dir);
        dir.y += 20.0f;
        if (0.0f == dir.x && 0.0f == dir.y && 0.0f == dir.z) {
            Vec fallback = { 0.0f, 0.0f, 0.0f };
            fallback.x = (f32)*(s32 *)(npc + 0x508);
            dir = fallback;
        } else {
            PSVECNormalize(&dir, &dir);
        }
        *(f32 *)(npc + 0x514) = dir.x;
        *(f32 *)(npc + 0x518) = dir.y;
        *(f32 *)(npc + 0x51c) = dir.z;
    }
    evtSetFloat(evt, v0, dur * (*(f32 *)(npc + 0x514) * speed) + *(f32 *)(npc + 0x2a0));
    evtSetFloat(evt, v1, dur * (*(f32 *)(npc + 0x518) * speed) + *(f32 *)(npc + 0x2a4));
    evtSetFloat(evt, v2, dur * (*(f32 *)(npc + 0x51c) * speed) + *(f32 *)(npc + 0x2a8));
    evtSetValue(evt, v3, (s32)(1000.0f * dur));
    evtSetFloat(evt, v4, speed);
    return 2;
}

} // extern "C"
