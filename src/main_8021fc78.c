#include <common.h>

extern "C" {

extern void spsndSFXOff(u32 sfx);

void func_8021fc78(u8 *npc);

void func_8021fc78(u8 *npc)
{
    if (*(u32 *)(npc + 0x520) != 0xffffffffU) {
        spsndSFXOff(*(u32 *)(npc + 0x520));
        *(u32 *)(npc + 0x520) = 0xffffffffU;
    }
}

} // extern "C"
