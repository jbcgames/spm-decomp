#include <common.h>

extern "C" {

extern u8 lbl_8048c660[];
extern u8 *npcGetPartById(u8 *npc, s32 id);
extern void spsndSFXOff(s32 id);

void func_80203b5c(u8 *npc);

void func_80203b5c(u8 *npc)
{
    u8 *tbl;
    u8 *part;
    npcGetPartById(npc, 2);
    switch (*(s32 *)(npc + 0x49c)) {
    case 0x13b:
        tbl = lbl_8048c660 + 0x1b0;
        break;
    case 0x13c:
        tbl = lbl_8048c660 + 0x1e4;
        break;
    default:
        tbl = lbl_8048c660 + 0x218;
        break;
    }
    part = npcGetPartById(npc, 1);
    *(u8 **)(part + 0x4c) = tbl;
    *(u32 *)(part + 0x30) &= ~0x80000000U;
    part = npcGetPartById(npc, 2);
    *(u32 *)(part + 0x2c) &= ~6U;
    *(f32 *)(part + 0x20) = 16.0f;
    *(f32 *)(part + 0x24) = 32.0f;
    *(u8 **)(part + 0x4c) = tbl;
    *(u32 *)(part + 0x30) &= ~0x80000000U;
    if (*(s32 *)(npc + 0x530) != -1) {
        spsndSFXOff(*(s32 *)(npc + 0x530));
        *(s32 *)(npc + 0x530) = -1;
    }
}

} // extern "C"
