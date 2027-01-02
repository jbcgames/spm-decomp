#include <common.h>

extern "C" {

extern void evtSetValue(u8 *evt, s32 var, s32 val);
extern u8 *npcGetWorkPtr(void);

s32 func_802018c0(u8 *evt, s32 isFirstCall);

s32 func_802018c0(u8 *evt, s32 isFirstCall)
{
    s32 var = (*(s32 **)(evt + 0x14))[0];
    u8 *npc = *(u8 **)(evt + 0x168);
    u8 *wp;
    s32 n, i;
    u8 *cur;
    (void)isFirstCall;
    evtSetValue(evt, var, 0);
    wp = npcGetWorkPtr();
    n = *(s32 *)(wp + 4);
    cur = *(u8 **)(wp + 8);
    for (i = 0; i < n; i++, cur += 0x748) {
        if ((*(u32 *)(cur + 8) & 1U) && *(s32 *)(cur + 0x49c) == 0xb1) {
            if (__fabsf(*(f32 *)(npc + 0x2a0) - *(f32 *)(cur + 0x2a0)) > 90.0f) {
                continue;
            }
            if (*(s32 *)(cur + 0x510) == 3) {
                return 2;
            }
        }
    }
    evtSetValue(evt, var, 1);
    return 2;
}

} // extern "C"
