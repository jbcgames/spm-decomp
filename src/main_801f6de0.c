#include <common.h>

extern "C" {

extern void spsndSFXOff(s32 sfx);

void func_801f6de0(u8 *npc);

void func_801f6de0(u8 *npc)
{
    if (*(s32 *)(npc + 0x538) != -1) {
        spsndSFXOff(*(s32 *)(npc + 0x538));
        *(s32 *)(npc + 0x538) = -1;
    }
}

} // extern "C"
