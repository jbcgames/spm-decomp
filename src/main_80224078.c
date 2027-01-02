#include <common.h>

extern "C" {

extern void spsndSFXOff(s32 sfx);

void func_80224078(u8 *npc);

void func_80224078(u8 *npc)
{
    spsndSFXOff(*(s32 *)(npc + 0x518));
    *(s32 *)(npc + 0x518) = -1;
}

} // extern "C"
