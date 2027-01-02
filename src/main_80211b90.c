#include <common.h>

extern "C" {

extern s32 func_8012b498(void);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);

s32 func_80211b90(u8 *evt, s32 isFirstCall);

s32 func_80211b90(u8 *evt, s32 isFirstCall)
{
    s32 var = (*(s32 **)(evt + 0x14))[0];
    f32 val = 1.0f;
    (void)isFirstCall;
    if (func_8012b498() != 0) {
        val = 0.1f;
    }
    evtSetFloat(evt, var, val);
    return 2;
}

} // extern "C"
