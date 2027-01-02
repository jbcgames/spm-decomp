#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern f32 angleABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern f32 compAngle(f32 a, f32 b);
extern s32 func_801b20dc(u8 *npc);

s32 func_801d6c40(u8 *npc);

s32 func_801d6c40(u8 *npc)
{
    u8 *m = marioGetPtr();
    u8 *part;
    f32 a1, a2;
    if (m == NULL) {
        return 0;
    }
    part = npcGetPartById(npc, 2);
    a1 = angleABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8), *(f32 *)(part + 8), *(f32 *)(part + 0x10));
    a2 = angleABf(*(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a8), *(f32 *)(m + 0x5c), *(f32 *)(m + 0x64));
    if (__fabsf(compAngle(a1, a2)) >= 90.0f) {
        return 0;
    }
    return func_801b20dc(npc);
}

} // extern "C"
