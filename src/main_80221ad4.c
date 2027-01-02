#include <common.h>

extern "C" {

extern u8 *marioGetPtr(void);
extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern s32 camCheck3d(s32 camId);

s32 func_80221ad4(u8 *evt, s32 isFirstCall);

s32 func_80221ad4(u8 *evt, s32 isFirstCall)
{
    s32 var = (*(s32 **)(evt + 0x14))[0];
    u8 *m = marioGetPtr();
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    evtSetValue(evt, var, 0);
    if (camCheck3d(*(s32 *)(m + 0x120)) == 0) {
        if (__fabsf(*(f32 *)(m + 0x5c) - *(f32 *)(npc + 0x2a0)) > 400.0f) {
            evtSetValue(evt, var, 1);
        }
    }
    return 2;
}

} // extern "C"
