#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);

void func_8021dfe0(u8 *npc);

void func_8021dfe0(u8 *npc)
{
    u8 *m = marioGetPtr();
    if (*(s32 *)(npc + 0x51c) == 0) {
        *(f32 *)(npc + 0x45c) = 3.0f;
        *(f32 *)(npc + 0x44c) = 0.0f;
        *(s32 *)(npc + 0x53c) = (s32)(*(f32 *)(npc + 0x2a0) - *(f32 *)(m + 0x5c));
        *(s32 *)(npc + 0x540) = (s32)(*(f32 *)(npc + 0x2a4) - *(f32 *)(m + 0x60));
        *(s32 *)(npc + 0x544) = (s32)(*(f32 *)(npc + 0x2a8) - *(f32 *)(m + 0x64));
        *(s32 *)(npc + 0x51c) = 2;
    }
}

} // extern "C"
