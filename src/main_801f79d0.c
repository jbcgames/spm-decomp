#include <common.h>

extern "C" {

extern s32 irand(s32 n);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_801f79d0(u8 *evt, s32 isFirstCall);

s32 func_801f79d0(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *sub = *(u8 **)(npc + 0x510);
    f32 val = (f32)(irand(0x9c4) + 0x5dc) + (f32)(*(s32 *)(sub + 0) * 0x3e8);
    (void)isFirstCall;
    switch (*(s32 *)(npc + 0x514)) {
    case 0:
    case 1:
        val /= 0.8f;
        break;
    case 2:
        val /= 0.6f;
        break;
    }
    evtSetValue(evt, args[0], (s32)val);
    return 2;
}

} // extern "C"
