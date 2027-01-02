#include <common.h>

extern "C" {

extern u8 lbl_80496658[];
extern u8 lbl_8049666c[];
extern u8 *npcGetPartById(u8 *npc, s32 id);

s32 func_80207a24(u8 *evt, s32 isFirstCall);

s32 func_80207a24(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *part = npcGetPartById(npc, 1);
    (void)isFirstCall;
    *(f32 *)(npc + 0xe8) = 1.0f;
    *(f32 *)(part + 0xf8) = 1.0f;
    switch (*(s32 *)(npc + 0x4a0)) {
    case 0x14b:
        *(void **)(part + 0x4c) = lbl_8049666c;
        *(s32 *)(part + 0x378) = 10;
        break;
    default:
        *(void **)(part + 0x4c) = lbl_80496658;
        *(s32 *)(part + 0x378) = 3;
        break;
    }
    *(f32 *)(npc + 0x474) = 600.0f;
    return 2;
}

} // extern "C"
