#include <common.h>

extern "C" {

extern s32 func_801e467c(u8 *npc);
extern void evtSetValue(u8 *evt, s32 var, s32 val);

s32 func_802208b4(u8 *evt, s32 isFirstCall);

s32 func_802208b4(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;
    evtSetValue(evt, args[0], func_801e467c(*(u8 **)(evt + 0x168)));
    return 2;
}

} // extern "C"
