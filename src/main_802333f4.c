#include <common.h>

extern "C" {

extern void spsndSFXOff(s32 sfx);

void func_802333f4(u8 *npc);

void func_802333f4(u8 *npc)
{
    *(u32 *)(npc + 8) &= ~0x800U;
    if (*(s32 *)(npc + 0x524) != -1) {
        spsndSFXOff(*(s32 *)(npc + 0x524));
        *(s32 *)(npc + 0x524) = -1;
    }
}

} // extern "C"
