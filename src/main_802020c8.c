#include <common.h>

extern "C" {

extern u32 wpadGetButtonsPressed(s32 chan);

s32 func_802020c8(u8 *evt, s32 isFirstCall);

s32 func_802020c8(u8 *evt, s32 isFirstCall)
{
    (void)evt;
    (void)isFirstCall;
    return wpadGetButtonsPressed(0) != 0 ? 2 : 0;
}

} // extern "C"
