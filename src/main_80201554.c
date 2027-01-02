#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern u8 *marioGetPtr(void);
extern void PSVECScale(struct Vec3 *src, struct Vec3 *dst, f32 scale);
extern void PSVECAdd(u8 *a, struct Vec3 *b, struct Vec3 *dst);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);

s32 func_80201554(u8 *evt, s32 isFirstCall);

s32 func_80201554(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    struct Vec3 v;
    (void)isFirstCall;
    marioGetPtr();
    v.x = -(*(f32 *)(npc + 0x510));
    v.y = -(*(f32 *)(npc + 0x514));
    v.z = -(*(f32 *)(npc + 0x518));
    PSVECScale(&v, &v, 100.0f);
    PSVECAdd(npc + 0x2a0, &v, &v);
    evtSetFloat(evt, -30000000, v.x);
    evtSetFloat(evt, -29999999, v.y);
    evtSetFloat(evt, -29999998, v.z);
    return 2;
}

} // extern "C"
