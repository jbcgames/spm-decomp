#include <common.h>

extern "C" {

struct Vec3 { f32 x, y, z; };
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void func_801b4fcc(u8 *part, struct Vec3 *pos);
extern void func_800c7944(s32 a, f32 x, f32 y, f32 z, f32 s);

s32 func_801f2f78(u8 *evt, s32 isFirstCall);

s32 func_801f2f78(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *part = npcGetPartById(npc, 6);
    (void)isFirstCall;
    if (*(s32 *)(part + 0x2a8) == 0) {
        return 0;
    }
    *(s32 *)(part + 0x2b0) += (s32)(1000.0f * *(f32 *)(npc + 0x444));
    if (*(s32 *)(part + 0x2b0) >= *(s32 *)(part + 0x2ac)) {
        struct Vec3 pos;
        *(s32 *)(part + 0x2b0) -= *(s32 *)(part + 0x2ac);
        func_801b4fcc(part, &pos);
        func_800c7944(0x1b, pos.x, pos.y, pos.z, 2.0f * *(f32 *)(npc + 0xe4));
    }
    return 0;
}

} // extern "C"
