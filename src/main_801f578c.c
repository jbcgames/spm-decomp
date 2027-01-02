#include <common.h>

extern "C" {

extern s32 evtGetValue(u8 *evt, s32 var);

s32 func_801f578c(u8 *evt, s32 isFirstCall);

s32 func_801f578c(u8 *evt, s32 isFirstCall)
{
    s32 *args = *(s32 **)(evt + 0x14);
    (void)isFirstCall;
    *(s32 *)(*(u8 **)(*(u8 **)(evt + 0x168) + 0x510) + 0x6f4) = evtGetValue(evt, args[0]);
    return 2;
}

} // extern "C"
