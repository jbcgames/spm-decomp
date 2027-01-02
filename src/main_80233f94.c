#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern u8 *npcIdToPtr(s32 id);

s32 func_80233f94(u8 *evt, s32 isFirstCall);

s32 func_80233f94(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    marioGetPtr();
    *(u32 *)(npc + 8) |= 0x800U;
    if (*(f32 *)(npc + 0x45c) <= *(f32 *)(npc + 0x44c) && npcIdToPtr(*(s32 *)(npc + 0x544)) == NULL) {
        *(u32 *)(npc + 8) &= ~0x800U;
    }
    return 0;
}

} // extern "C"
