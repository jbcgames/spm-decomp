#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *evtNpcNameToPtr(u8 *evt, s32 name);

s32 func_8022b310(u8 *evt, s32 isFirstCall);

s32 func_8022b310(u8 *evt, s32 isFirstCall)
{
    u8 *npc = evtNpcNameToPtr(evt, evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]));
    (void)isFirstCall;
    if (npc != NULL) {
        *(f32 *)(npc + 0x548) = 8.0f;
        *(f32 *)(npc + 0x54c) = 4.0f;
        *(f32 *)(npc + 0x540) = 0.0f;
        *(f32 *)(npc + 0x544) = 0.0f;
        *(f32 *)(npc + 0x534) = 65.0f;
        *(f32 *)(npc + 0x53c) = 65.0f;
        *(f32 *)(npc + 0x538) = 140.0f - *(f32 *)(npc + 0x2a4);
    }
    return 2;
}

} // extern "C"
