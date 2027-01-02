#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void marioKeyOn(void);
extern void marioCtrlOn(void);
extern u8 *camGetPtr(s32 id);
extern void spsndSFXOff(s32 sfxId);

void func_80202918(u8 *npc);

void func_80202918(u8 *npc)
{
    u8 *mario = marioGetPtr();
    u8 *part = npcGetPartById(npc, 2);

    *(u32 *)(part + 0x2c) |= 6U;
    *(u32 *)(part + 0x30) |= 0x80000000U;

    if (*(s32 *)(npc + 0x520) == 1 || *(s32 *)(npc + 0x520) == 2)
    {
        marioKeyOn();
        marioCtrlOn();
        *(u32 *)(mario + 8) &= ~1U;
        *(u32 *)camGetPtr(0xb) &= ~0x4000U;
        *(s32 *)(npc + 0x6e4) = 0;
    }

    *(s32 *)(npc + 0x520) = 0;

    if (*(s32 *)(npc + 0x534) != -1)
    {
        spsndSFXOff(*(s32 *)(npc + 0x534));
        *(s32 *)(npc + 0x534) = -1;
    }
    if (*(s32 *)(npc + 0x538) != -1)
    {
        spsndSFXOff(*(s32 *)(npc + 0x538));
        *(s32 *)(npc + 0x538) = -1;
    }
    if (*(s32 *)(npc + 0x53c) != -1)
    {
        spsndSFXOff(*(s32 *)(npc + 0x53c));
        *(s32 *)(npc + 0x53c) = -1;
    }
    if (*(s32 *)(npc + 0x540) != -1)
    {
        spsndSFXOff(*(s32 *)(npc + 0x540));
        *(s32 *)(npc + 0x540) = -1;
    }
    if (*(s32 *)(npc + 0x544) != -1)
    {
        spsndSFXOff(*(s32 *)(npc + 0x544));
        *(s32 *)(npc + 0x544) = -1;
    }
    if (*(s32 *)(npc + 0x548) != -1)
    {
        spsndSFXOff(*(s32 *)(npc + 0x548));
        *(s32 *)(npc + 0x548) = -1;
    }
}

} // extern "C"
