#include <common.h>

extern "C" {

extern void spsndSFXOff(s32 sfx);

void func_80200e40(u8 *npc);

void func_80200e40(u8 *npc)
{
    spsndSFXOff(*(s32 *)(npc + 0x510));
    *(s32 *)(npc + 0x510) = -1;
}

} // extern "C"
