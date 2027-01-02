#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern u8 *npcGetWorkPtr(void);

s32 func_8024bba0(void);

s32 func_8024bba0(void)
{
    s32 count = 0;
    u8 *m = marioGetPtr();
    u8 *wp = npcGetWorkPtr();
    s32 n = *(s32 *)(wp + 4);
    u8 *npc = *(u8 **)(wp + 8);
    s32 i;
    for (i = 0; i < n; i++, npc += 0x748) {
        if ((*(u32 *)(npc + 8) & 1U) && *(s32 *)(npc + 0x49c) == 0x1c4) {
            if (!(__fabsf(*(f32 *)(m + 0x5c) - *(f32 *)(npc + 0x2a0)) > 360.0f)) {
                count++;
            }
        }
    }
    return count;
}

} // extern "C"
