#include <common.h>

extern "C" {

extern void spsndSFXOff(s32 sfx);

void func_802239d8(u8 *npc);

void func_802239d8(u8 *npc)
{
    spsndSFXOff(*(s32 *)(npc + 0x51c));
    *(s32 *)(npc + 0x51c) = -1;
}

} // extern "C"
