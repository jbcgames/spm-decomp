#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 arg);
extern u8 *evtNpcNameToPtr(u8 *evt, s32 name);

s32 func_801e3f2c(u8 *evt, s32 isFirstCall);

s32 func_801e3f2c(u8 *evt, s32 isFirstCall)
{
    u8 *npc = evtNpcNameToPtr(evt, evtGetValue(evt, (*(s32 **)(evt + 0x14))[0]));
    (void)isFirstCall;
    if (npc == NULL) {
        return 2;
    }
    *(f32 *)(npc + 0x3bc) = 260.0f;
    *(s32 *)(npc + 0x41c) = 0;
    *(s32 *)(npc + 0x418) = 0;
    *(f32 *)(npc + 0x420) = 0.0f;
    return 2;
}

} // extern "C"
