#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern u8 *animPoseGetAnimBaseDataPtr(s32 id);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);

s32 func_801f7544(u8 *evt, s32 isFirstCall);

s32 func_801f7544(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *base = animPoseGetAnimBaseDataPtr(*(s32 *)(npc + 0x44));
    struct Vec3 v1, v2, v3, v4;
    (void)isFirstCall;
    v1.x = *(f32 *)(base + 0xd0);
    v1.y = *(f32 *)(base + 0xd4);
    v1.z = *(f32 *)(base + 0xd8);
    v3 = v1;
    v2.x = *(f32 *)(base + 0xdc);
    v2.y = *(f32 *)(base + 0xe0);
    v2.z = *(f32 *)(base + 0xe4);
    v4 = v2;
    evtSetFloat(evt, args[0], (*(f32 *)(npc + 0xf4) * (f32)__fabs(v4.y - v3.y)) * 0.5f);
    return 2;
}

} // extern "C"
