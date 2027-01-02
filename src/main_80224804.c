#include <common.h>

extern "C" {

extern u8 lbl_804c3f48[];
extern u8 lbl_804c4168[];
extern u8 *npcGetPartById(u8 *npc, s32 id);

s32 func_80224804(u8 *evt, s32 isFirstCall);

s32 func_80224804(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *part = npcGetPartById(npc, 1);
    (void)isFirstCall;
    *(f32 *)(npc + 0x51c) = 0.0f;
    *(f32 *)(npc + 0x520) = 0.0f;
    *(s32 *)(npc + 0x538) = 0;
    *(f32 *)(npc + 0x470) = 1.0f;
    *(s32 *)(npc + 0x524) = 0;
    *(void **)(part + 0x4c) = lbl_804c4168;
    *(void **)(npc + 0x8c) = lbl_804c3f48;
    return 2;
}

} // extern "C"
