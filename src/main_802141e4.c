#include <common.h>

extern "C" {

extern u8 *npcGetPartById(u8 *npc, s32 partId);
extern void func_8023b38c(u32 sfx, s32 arg);
extern void spsndSFXOff(u32 sfx);

void func_802141e4(u8 *npc);

void func_802141e4(u8 *npc)
{
    u8 *part = npcGetPartById(npc, 1);

    if (*(u32 *)(part + 0x2b0) != 0xffffffffU)
    {
        func_8023b38c(*(u32 *)(part + 0x2b0), 500);
        *(u32 *)(part + 0x2b0) = 0xffffffffU;
    }
    if (*(u32 *)(part + 0x2ac) != 0xffffffffU)
    {
        func_8023b38c(*(u32 *)(part + 0x2ac), 500);
        *(u32 *)(part + 0x2ac) = 0xffffffffU;
    }
    if (*(s32 *)(npc + 0x530) == 0 && *(u32 *)(npc + 0x534) != 0xffffffffU)
    {
        spsndSFXOff(*(u32 *)(npc + 0x534));
        *(u32 *)(npc + 0x534) = 0xffffffffU;
    }
}

} // extern "C"
