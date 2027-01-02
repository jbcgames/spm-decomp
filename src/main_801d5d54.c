#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *npcIdToPtr(s32 id);

s32 func_801d5d54(u8 *evt, s32 isFirstCall);

s32 func_801d5d54(u8 *evt, s32 isFirstCall)
{
    u8 *npc = *(u8 **)(evt + 0x168);
    s32 mode = evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]);
    u8 *p = (mode != 0) ? *(u8 **)(npc + 0x520) : *(u8 **)(npc + 0x51c);
    (void)isFirstCall;
    if (mode != 0 && npcIdToPtr(*(s32 *)(npc + 0x510)) == NULL) {
        return 2;
    }
    *(s32 *)(p + 0x50) = *(s32 *)(npc + 0x2ec);
    *(f32 *)(p + 0) = *(f32 *)(npc + 0x2a0);
    *(f32 *)(p + 4) = 20.0f + *(f32 *)(npc + 0x2a4);
    *(f32 *)(p + 8) = *(f32 *)(npc + 0x2a8);
    *(f32 *)(p + 0x40) = 45.0f;
    *(f32 *)(p + 0x3c) = 45.0f;
    *(f32 *)(p + 0x44) = 0.0f;
    *(s32 *)(p + 0x4c) = *(s32 *)(npc + 0x524);
    *(s32 *)(p + 0x48) = 0;
    return 2;
}

} // extern "C"
