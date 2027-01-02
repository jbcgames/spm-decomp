#include <common.h>

extern "C" {

extern void evtDeleteID(s32 id);
extern void spsndSFXOff(s32 id);

s32 func_8022d5cc(u8 *evt, s32 isFirstCall);

s32 func_8022d5cc(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);

    (void)isFirstCall;
    if (*(s32 *)(npc + 0x530) != 0)
    {
        evtDeleteID(*(s32 *)(npc + 0x530));
        *(s32 *)(npc + 0x530) = 0;
    }
    if (*(u32 *)(npc + 0x534) != 0xffffffffU)
    {
        spsndSFXOff(*(s32 *)(npc + 0x534));
        *(s32 *)(npc + 0x534) = -1;
    }
    return 2;
}

} // extern "C"
