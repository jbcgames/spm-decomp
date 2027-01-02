#include <common.h>

extern "C" {

extern u8 *gp;
extern u8 *marioGetPtr(void);
extern void evtSetFloat(u8 *evt, s32 var, f32 val);

s32 func_8020583c(u8 *evt, s32 isFirstCall);

s32 func_8020583c(u8 *evt, s32 isFirstCall)
{
    s32 var = (*(s32 **)(evt + 0x14))[0];
    u8 *m = marioGetPtr();
    u8 *npc = *(u8 **)(evt + 0x168);
    (void)isFirstCall;
    if (*(f32 *)(npc + 0x444) > 0.0f) {
        evtSetFloat(evt, var, (f32)__fabs(*(f32 *)(m + 0x114) / *(f32 *)(npc + 0x444)));
    } else {
        evtSetFloat(evt, var, (f32)__fabs(*(f32 *)(m + 0x114) * (f32)*(s32 *)(gp + 4)));
    }
    return 2;
}

} // extern "C"
