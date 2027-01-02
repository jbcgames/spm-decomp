#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern void *func_800b9f74(s32 a, f32 x, f32 y, f32 z, f32 s);
extern void func_800ba068(void *e, s32 a, u8 *pos);
extern void *func_800be234(s32 a, f32 x, f32 y, f32 z, f32 s);
extern void func_800be490(void *e, f32 angle);

s32 func_80231f38(u8 *evt, s32 isFirstCall);

s32 func_80231f38(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    f32 ang;
    struct Vec3 pos;
    void *e;
    (void)isFirstCall;
    e = func_800b9f74(0, *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4), *(f32 *)(npc + 0x2a8), 1.0f);
    func_800ba068(e, -1, npc + 0x24);
    if (*(s32 *)(npc + 0x508) >= 0) {
        ang = 180.0f;
    } else {
        ang = 0.0f;
    }
    pos.x = *(f32 *)(npc + 0x2a0);
    pos.y = *(f32 *)(npc + 0x2a4) + 50.0f;
    pos.z = *(f32 *)(npc + 0x2a8);
    e = func_800be234(0, pos.x, pos.y, pos.z, 1.0f);
    func_800be490(e, ang);
    return 2;
}

} // extern "C"
