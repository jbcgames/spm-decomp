#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern s32 func_801b24c0(u8 *npc);
extern s32 func_801b20dc(u8 *npc);
extern f32 distABf(f32 x1, f32 y1, f32 x2, f32 y2);
extern s32 irand(s32 n);

s32 func_80217854(u8 *npc);

s32 func_80217854(u8 *npc)
{
    u8 *m = marioGetPtr();
    if (func_801b24c0(npc) == 0) {
        return func_801b20dc(npc);
    }
    if (*(s32 *)(npc + 0x52c) == 1) {
        *(f32 *)(npc + 0x45c) = 2.0f;
        *(f32 *)(npc + 0x44c) = 0.0f;
        *(s32 *)(npc + 0x52c) = 2;
    }
    if (*(s32 *)(npc + 0x52c) == 2 && *(f32 *)(npc + 0x45c) >= *(f32 *)(npc + 0x44c)) {
        return func_801b20dc(npc);
    }
    *(s32 *)(npc + 0x52c) = 0;
    if (distABf(*(f32 *)(m + 0x5c), *(f32 *)(m + 0x60), *(f32 *)(npc + 0x2a0), *(f32 *)(npc + 0x2a4)) < 80.0f && irand(0x78) == 0x78) {
        return func_801b20dc(npc);
    }
    return 0;
}

} // extern "C"
